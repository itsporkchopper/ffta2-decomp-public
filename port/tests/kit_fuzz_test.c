/* kit_fuzz_test ROM EXAMPLES_DIR [--child CASE]: a deterministic robustness
 * suite for port/kit, run under AddressSanitizer and UBSan.
 *
 * Every case draws on a canvas pre-filled with a sentinel, through a clip,
 * and checks that nothing outside the clip changed; that nothing crashes
 * (the sanitizers abort), hangs (an alarm per case) or runs pathologically
 * long (a per-case time limit). Inputs come from a fixed-seed xorshift
 * generator; each case reseeds from (section, iteration), and a crash or a
 * hang prints both and the input being drawn.
 *
 * Sections: scene parser fuzz (grammar-built lines, mutated examples,
 * random bytes, boundary cases), every drawing primitive with adversarial
 * geometry, the asset accessors with bad indices, the ROM-only parsers on
 * mutated real files, language switching and open/free cycles, and the
 * whole subset again in child processes (one ROM state each: none,
 * truncated, corrupted) so no cache carries over between ROM states. */
#include <limits.h>
#include <signal.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <dirent.h>

#include <sanitizer/allocator_interface.h>
#include <sanitizer/common_interface_defs.h>

#include "art.h"
#include "dsl.h"
#include "font.h"
#include "kit.h"
#include "kit_anim.h"
#include "kit_assets.h"
#include "kit_display.h"
#include "kit_efx.h"
#include "kit_layout.h"
#include "kit_map.h"
#include "kit_motion.h"
#include "kit_paper.h"
#include "kit_nc.h"
#include "kit_scene.h"
#include "kit_screen.h"
#include "kit_sound.h"
#include "kit_sprite.h"
#include "kit_view.h"
#include "kit_widgets.h"
#include "romfs.h"
#include "text.h"

extern char **environ;

static int checks, failures;
static char where[256];
static const char *input;
static size_t input_len;

static void context(void)
{
    fprintf(stderr, "kit_fuzz_test: at %s\n", where);
    if (input) {
        size_t n = input_len < 4096 ? input_len : 4096;
        fprintf(stderr, "input (%zu bytes%s):\n", input_len, n < input_len ? ", first 4096" : "");
        fwrite(input, 1, n, stderr);
        fputc('\n', stderr);
    }
}

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 60) { \
                printf("FAIL %s:%d [%s]: ", __FILE__, __LINE__, where); \
                printf(__VA_ARGS__); \
                printf("\n"); \
                if (input && failures <= 10) { \
                    size_t n_ = input_len < 1024 ? input_len : 1024; \
                    printf("  input: %.*s\n", (int)n_, input); \
                } \
            } \
        } \
    } while (0)

/* ------------------------------------------------------------- random */

enum { SEED = 0x4b17f022u };
static unsigned long long rng;

static unsigned long long next64(void)
{
    rng ^= rng >> 12, rng ^= rng << 25, rng ^= rng >> 27;
    return rng * 0x2545f4914f6cdd1dull;
}

static unsigned int next32(void) { return (unsigned int)(next64() >> 32); }
static int below(int n) { return n > 0 ? (int)(next32() % (unsigned int)n) : 0; }
static int range(int lo, int hi) { return lo + below(hi - lo + 1); }

/* Every case reseeds from its section and iteration, so one replays alone. */
/* A cell that gives the list inside it two items of the same kind, one level deeper. */
static int nested_calls[8], nested_id;
static int nested_cell(void *user, KitLayout *cells, int item)
{
    int level = (int)(long)user;
    (void)item;
    nested_calls[level]++;
    if (level + 1 < 8)
        kit_layout_list(cells, nested_id, 2, nested_cell, (void *)(long)(level + 1));
    return 1;
}

static void begin(const char *section, int iter)
{
    rng = ((unsigned long long)SEED << 32) ^ ((unsigned long long)(unsigned char)section[0] << 56) ^
          (unsigned long long)strlen(section) * 0x9e3779b97f4a7c15ull ^ (unsigned long long)iter * 0xbf58476d1ce4e5b9ull;
    for (const char *p = section; *p; p++)
        rng = rng * 31 + (unsigned char)*p;
    if (!rng)
        rng = 1;
    for (int i = 0; i < 4; i++)
        next64();
    snprintf(where, sizeof where, "section=%s seed=0x%x iter=%d", section, SEED, iter);
    input = NULL, input_len = 0;
    alarm(20);
}

static const int ADV[] = {INT_MIN, INT_MIN + 1, -1000000000, -65536, -4097, -1000, -257, -17, -2, -1, 0, 1, 2, 3, 7,
                          8, 15, 16, 31, 100, 255, 256, 359, 360, 639, 640, 1000, 4096, 65535, 65536, 1000000000,
                          INT_MAX - 1, INT_MAX};
enum { NADV = sizeof ADV / sizeof ADV[0] };

static int adv(void)
{
    switch (below(4)) {
    case 0: return range(-2000, 2000);
    case 1: return range(-20, 700);
    default: return ADV[below(NADV)];
    }
}

static UiRect adv_rect(void)
{
    if (below(3) == 0)
        return (UiRect){range(-50, 650), range(-50, 370), range(-10, 400), range(-10, 300)};
    return (UiRect){adv(), adv(), adv(), adv()};
}

static double now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

/* ------------------------------------------------------------- canvas */

static const unsigned int SENTINEL = 0x5a3c96e1u;
static const UiRect CLIP = {200, 120, 240, 120};
static Canvas cv, other;

static void sentinel_all(void)
{
    canvas_clear(&cv, SENTINEL);
}

/* The part of CLIP on the canvas, computed without overflow. */
static UiRect allowed(UiRect clip)
{
    long long x0 = clip.x > 0 ? clip.x : 0, y0 = clip.y > 0 ? clip.y : 0;
    long long x1 = (long long)clip.x + clip.w, y1 = (long long)clip.y + clip.h;
    if (x1 > UI_W) x1 = UI_W;
    if (y1 > UI_H) y1 = UI_H;
    if (x1 <= x0 || y1 <= y0)
        return (UiRect){0, 0, 0, 0};
    return (UiRect){(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)};
}

static UiRect both(UiRect a, UiRect b)
{
    a = allowed(a);
    long long x0 = a.x > b.x ? a.x : b.x, y0 = a.y > b.y ? a.y : b.y;
    long long x1 = (long long)a.x + a.w, y1 = (long long)a.y + a.h;
    if ((long long)b.x + b.w < x1) x1 = (long long)b.x + b.w;
    if ((long long)b.y + b.h < y1) y1 = (long long)b.y + b.h;
    if (x1 <= x0 || y1 <= y0)
        return (UiRect){0, 0, 0, 0};
    return (UiRect){(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)};
}

/* Nothing outside OK changed; the canvas is the sentinel again after. */
static void check_clip(UiRect ok, const char *what)
{
    long bad = 0;
    int bx = -1, by = -1;
    for (int y = 0; y < UI_H; y++) {
        int inside_row = y >= ok.y && y < ok.y + ok.h;
        for (int x = 0; x < UI_W; x++) {
            if (inside_row && x >= ok.x && x < ok.x + ok.w)
                continue;
            if (cv.px[y][x] != SENTINEL) {
                if (!bad)
                    bx = x, by = y;
                bad++;
            }
        }
    }
    CHECK(bad == 0, "%s wrote %ld pixels outside clip {%d,%d,%d,%d}, first at %d,%d", what, bad, ok.x, ok.y, ok.w,
          ok.h, bx, by);
    if (bad)
        sentinel_all();
    else
        for (int y = ok.y; y < ok.y + ok.h; y++)
            for (int x = ok.x; x < ok.x + ok.w; x++)
                cv.px[y][x] = SENTINEL;
}

static int untouched(void)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (cv.px[y][x] != SENTINEL)
                return 0;
    return 1;
}

/* A clip for a case: mostly the fixed middle one, sometimes adversarial. */
static UiRect pick_clip(void)
{
    int k = below(10);
    if (k < 7)
        return CLIP;
    if (k == 7)
        return KIT_ALL;
    return adv_rect();
}

/* ------------------------------------------------------------- buffers */

typedef struct {
    char *p;
    size_t n, cap;
} Buf;

static void bput(Buf *b, const char *s, size_t n)
{
    if (b->n + n + 1 > b->cap) {
        size_t cap = b->cap ? b->cap : 256;
        while (cap < b->n + n + 1)
            cap *= 2;
        char *grown = realloc(b->p, cap);
        if (!grown)
            abort();
        b->p = grown, b->cap = cap;
    }
    memcpy(b->p + b->n, s, n);
    b->n += n;
    b->p[b->n] = 0;
}

static void bstr(Buf *b, const char *s) { bput(b, s, strlen(s)); }

static void bprintf(Buf *b, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void bprintf(Buf *b, const char *fmt, ...)
{
    char tmp[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    if (n > 0)
        bput(b, tmp, (size_t)n < sizeof tmp ? (size_t)n : sizeof tmp - 1);
}

static void bclear(Buf *b)
{
    b->n = 0;
    if (b->p)
        b->p[0] = 0;
}

/* --------------------------------------------------------- vocabulary */

static const char *const COMMANDS[] = {
    "origin", "anchor", "ds", "backdrop", "clip", "fill", "gradient", "outline", "line", "dim", "brightness",
    "frame", "message", "messagebox", "textbox", "text", "piece", "slice", "image", "sprite", "display", "face",
    "item", "itemrow", "unit", "status", "button", "number", "gauge", "gaugeart", "forecast", "vgauge",
    "scrollbar", "cursor", "indicator", "arrow", "pagearrow", "more", "list", "row", "tabs", "label", "hints",
    "hint", "layout", "set",
    /* effects, actors and themed pieces */
    "actor", "bar", "bloom", "blur", "bolt", "desaturate", "glow", "ground", "mosaic", "particles", "popup", "rays",
    "ring", "say", "scanlines", "shockwave", "slash", "theme", "vignette", "window", "zoom", "aberration",
    "speedlines", "tint", "shadow", "strip", "softextend", "dialogue",
};
enum { NCOMMANDS = sizeof COMMANDS / sizeof COMMANDS[0] };

static const char *const KEYS[] = {
    "style", "palette", "color", "alpha", "scale", "title", "title2", "placement", "face", "reveal", "width", "ink",
    "align", "valign", "tint", "w", "h", "mode", "at", "direction", "tick", "variant", "number", "fit", "digits",
    "spacing", "track", "thumb", "selected", "first", "visible", "header", "icon", "device", "opacity", "show",
    "text", "rect", "percent", "dim", "x", "y", "items", "select", "t", "valueink", "page", "flip", "gil", "message",
    "amount", "blur", "color2", "count", "dissolve", "duration", "dx", "dy", "flash", "flashcolor", "from", "gray",
    "inner", "kind", "life", "lift", "outline", "passes", "period", "radius", "role", "seed", "size", "speed",
    "strength", "sweep", "sx", "sy", "tdx", "tdy", "thickness", "threshold", "trail", "tticks", "cx", "cy",
    "event", "book",
};
static const char *const FLAGS[] = {
    "right", "flip", "more", "center", "modal", "wrap", "shadow", "once", "zero", "noscroll", "disabled", "left",
    "origin", "waves", "horizontal", "smooth", "grid", "down", "screen", "vertical", "selected", "off",
    "add", "paint", "themed", "around",
};
static const char *const WORDS[] = {
    "topleft", "top", "topright", "left", "center", "right", "bottomleft", "bottom", "bottomright", "framed", "full",
    "list", "plain", "mirror", "cover", "contain", "stretch", "tile", "extend", "none", "integer", "large", "medium",
    "small", "party", "battle", "save", "keyboard", "ds", "nintendo", "xbox", "playstation", "A", "B", "X", "Y",
    "L", "R", "LEFT", "DOWN", "UP", "RIGHT", "START", "SELECT", "texture", "scene", "ncsprite", "job", "tex", "area",
    "node", "cel", "frame", "glyph", "off", "x", "y", "xy", "middle",
    /* appended: the indices above are fixed offsets for tok_sig */
    "maptex", "efxtex", "efxsprite", "efxoam", "efxbg", "quest", "rumor", "notice",
};
static const char *const KINDS[] = {"texture", "scene", "ncsprite", "job", "tex", "area", "node", "cel", "frame", "glyph",
                                    "maptex", "efxtex", "efxsprite", "efxoam", "efxbg"};

static const char *FALLBACK_TEXTURES[] = {"win_sys_1", "win_sys_2", "com_figure", "com_key", "status_icon",
                                          "Hensei_4bit", "bt_win_gauge", "win_event", "nonexistent"};
static const char *FALLBACK_LAYOUT_FILES[] = {"Data", "shop_menu", "hensei", "bt_status", "nonexistent"};

typedef struct {
    const char *file;
    int id;
} LayoutRef;

static LayoutRef layouts[200];
static int nlayouts;
static const char *textures[400];
static int ntextures;

static void build_vocabulary(void)
{
    nlayouts = 0;
    for (int f = 0; f < kit_layout_file_count() && nlayouts < 190; f++) {
        const char *name = kit_layout_file(f);
        int n = kit_layout_ids(name);
        for (int k = 0; k < n && k < 8 && nlayouts < 190; k++) {
            int id = kit_layout_id(name, k);
            if (id >= 0)
                layouts[nlayouts++] = (LayoutRef){name, id};
        }
    }
    for (int i = 0; nlayouts < 5 && i < 5; i++)
        layouts[nlayouts++] = (LayoutRef){FALLBACK_LAYOUT_FILES[i], i};
    ntextures = 0;
    for (int i = 0; i < kit_texture_name_count() && ntextures < 390; i++)
        if (kit_texture_name(i))
            textures[ntextures++] = kit_texture_name(i);
    for (int i = 0; i < (int)(sizeof FALLBACK_TEXTURES / sizeof FALLBACK_TEXTURES[0]); i++)
        textures[ntextures++] = FALLBACK_TEXTURES[i];
}

static const char *pick_texture(void) { return textures[below(ntextures)]; }

static const char *pick_display(void)
{
    int n = kit_display_count();
    const KitDisplayInfo *info = n > 0 ? kit_display_info(below(n)) : NULL;
    return info && info->name ? info->name : "Title_Quest";
}

/* --------------------------------------------------------- token makers */

static void tok_num(Buf *b, int sane)
{
    if (sane && below(6)) {
        bprintf(b, "%d", range(-40, 680));
        return;
    }
    switch (below(15)) {
    case 0: bprintf(b, "0x%x", (unsigned int)adv()); break;
    case 1: bprintf(b, "-0x%x", (unsigned int)adv()); break;
    case 2: bstr(b, "99999999999999999999"); break;
    case 3: bstr(b, "-99999999999999999999"); break;
    case 4: bstr(b, below(2) ? "0x" : "-"); break;
    case 5: bstr(b, "+7"); break;
    case 6: bstr(b, below(2) ? "1e5" : "12abc"); break;
    case 7: bstr(b, below(2) ? "2147483648" : "-2147483649"); break;
    case 8: bstr(b, below(2) ? "0x80000000" : "0xffffffff"); break;
    case 9: bprintf(b, "%d", range(-3000, 3000)); break;
    default: bprintf(b, "%d", adv()); break;
    }
}

static void tok_color(Buf *b)
{
    switch (below(8)) {
    case 0: bstr(b, "#zzzzzz"); break;
    case 1: bstr(b, "#"); break;
    case 2: bstr(b, "#12345"); break;
    case 3: bstr(b, "#123456789"); break;
    case 4: bprintf(b, "#%08x", next32()); break;
    default: bprintf(b, "#%06x", next32() & 0xffffff); break;
    }
}

static int message_id(void)
{
    static const int ids[] = {24107, 11000, 11001, 11050, 0, 1, 999, 1000, 1999, 24000, 24999, 99999, 999999, -1, -1000};
    return below(3) ? ids[below((int)(sizeof ids / sizeof ids[0]))] : adv();
}

/* Kit markup pieces, valid and not. */
static void tok_markup(Buf *b, int pieces)
{
    for (int i = 0; i < pieces; i++) {
        switch (below(30)) {
        case 0: bstr(b, "Hello"); break;
        case 1: bstr(b, " "); break;
        case 2: bstr(b, "Potion of the Ancients"); break;
        case 3: bstr(b, below(2) ? "{A}" : "{B}"); break;
        case 4: bstr(b, below(2) ? "{X}" : "{R}"); break;
        case 5: bprintf(b, "{icon:%d}", below(2) ? range(-2, 40) : adv()); break;
        case 6: bprintf(b, "{item:%d}", range(-1, 3)); break;
        case 7: bprintf(b, "{color:%d}", below(2) ? range(0, 20) : adv()); break;
        case 8: bprintf(b, "{sub:%d}", range(-1, 300)); break;
        case 9: bprintf(b, "{left:%d}", below(2) ? range(0, 255) : adv()); break;
        case 10: bprintf(b, "{right:%d}", below(2) ? range(0, 255) : adv()); break;
        case 11: bstr(b, "{space}"); break;
        case 12: bstr(b, "{page}"); break;
        case 13: bprintf(b, "{msg:%d}", message_id()); break;
        case 14: bprintf(b, "{glyph:%d}", below(2) ? range(-1, 260) : adv()); break;
        case 15: bstr(b, "{{"); break;
        case 16: bstr(b, below(2) ? "{" : "}"); break;
        case 17: bstr(b, below(2) ? "{icon" : "{:}"); break;
        case 18: bstr(b, below(2) ? "{msg:}" : "{A:3}"); break;
        case 19: bstr(b, below(2) ? "\\\"" : "\\\\"); break;
        case 20: bstr(b, "\xc3\xa9\xff\x80"); break;
        case 21: {
            int n = range(50, 700);
            for (int k = 0; k < n; k++)
                bput(b, "W ", below(5) ? 1 : 2);
            break;
        }
        case 22: bstr(b, "{icon:0x1b}{icon:0x19}"); break;
        case 23: bstr(b, "{item:0}{item:1}"); break;
        case 24: bstr(b, "~`|^_$%&*"); break;
        default: bstr(b, "Buy"); break;
        }
    }
}

static void tok_quoted(Buf *b)
{
    bstr(b, "\"");
    tok_markup(b, range(0, 5));
    if (below(12))
        bstr(b, "\"");
}

static void tok_word(Buf *b)
{
    switch (below(6)) {
    case 0: bstr(b, pick_texture()); break;
    case 1: bstr(b, layouts[below(nlayouts)].file); break;
    case 2: bstr(b, pick_display()); break;
    default: bstr(b, WORDS[below((int)(sizeof WORDS / sizeof WORDS[0]))]); break;
    }
}

/* A value for event= (FILE:INDEX) or book= (BOOK:ENTRY:INDEX): mostly
 * well formed, in and out of range, sometimes malformed. */
static void tok_text_source(Buf *b, int book)
{
    static const char *const books[] = {"quest", "rumor", "notice", "nope", "", "QUEST"};
    if (below(8) == 0) {
        static const char *const bad[] = {"", ":", "1:", ":1", "1:2:3:4", "0x:1", "1:-", "a:b", "1:2:", "99999999999:0",
                                          "1 :2"};
        bstr(b, bad[below((int)(sizeof bad / sizeof bad[0]))]);
        return;
    }
    if (book)
        bprintf(b, "%s:", books[below(6) < 5 ? below(3) : 3 + below(3)]);
    int sane = below(3);
    bprintf(b, "%d:%d", sane ? range(-1, 600) : adv(), sane ? range(-1, 12) : adv());
}

static void tok_option(Buf *b)
{
    const char *key = KEYS[below((int)(sizeof KEYS / sizeof KEYS[0]))];
    bstr(b, key);
    bstr(b, "=");
    if (!strcmp(key, "event") || !strcmp(key, "book")) {
        if (below(6)) {
            tok_text_source(b, key[0] == 'b');
            return;
        }
    }
    switch (below(6)) {
    case 0: tok_color(b); break;
    case 1: tok_word(b); break;
    case 2: tok_quoted(b); break;
    default: tok_num(b, below(2)); break;
    }
}

static void tok_flag(Buf *b) { bstr(b, FLAGS[below((int)(sizeof FLAGS / sizeof FLAGS[0]))]); }

static void tok_random(Buf *b)
{
    switch (below(8)) {
    case 0: tok_num(b, 0); break;
    case 1: tok_color(b); break;
    case 2: tok_quoted(b); break;
    case 3: tok_word(b); break;
    case 4: tok_option(b); break;
    case 5: tok_flag(b); break;
    case 6: bstr(b, below(2) ? "#comment" : "{"); break;
    default: tok_num(b, 1); break;
    }
}

/* One argument by signature letter: n number, c colour, q quoted markup,
 * T texture, A anchor, D display, B button, F digit family, K image kind. */
static void tok_sig(Buf *b, char k, int sane)
{
    switch (k) {
    case 'n': tok_num(b, sane); break;
    case 'c': if (sane && below(4)) bprintf(b, "#%06x", next32() & 0xffffff); else tok_color(b); break;
    case 'q': tok_quoted(b); break;
    case 'T': bstr(b, pick_texture()); break;
    case 'A': bstr(b, WORDS[below(9)]); break;
    case 'D': if (below(4)) bstr(b, pick_display()); else tok_num(b, 0); break;
    case 'B': bstr(b, WORDS[32 + below(12)]); break;
    case 'F': bstr(b, WORDS[21 + below(6)]); break;
    case 'P': { /* kit_scene.c's particle kinds */
        static const char *const kinds[] = {"sparkle", "embers", "motes", "rain", "snow", "confetti", "heal", "burst",
                                            "dust"};
        if (below(6)) bstr(b, kinds[below(9)]); else tok_random(b);
        break;
    }
    case 'M': { /* kit_theme.h's theme names */
        static const char *const names[] = {"game", "field", "dusk", "glass", "paper"};
        if (below(6)) bstr(b, names[below(5)]); else tok_random(b);
        break;
    }
    default: tok_random(b); break;
    }
}

static const char *signature(const char *cmd)
{
    static const struct { const char *cmd, *sig; } sigs[] = {
        {"origin", "nn"}, {"anchor", "nnAnn"}, {"ds", "Ann"}, {"backdrop", "nnnnT"}, {"clip", "nnnn"},
        {"fill", "nnnnc"}, {"gradient", "nnnncc"}, {"outline", "nnnnc"}, {"line", "nnnnc"}, {"dim", "nnnn"},
        {"brightness", "nnnnn"}, {"frame", "nnnn"}, {"message", "nnn"}, {"messagebox", "nnnnq"},
        {"textbox", "nnnnq"}, {"text", "nnnnq"}, {"piece", "nnTn"}, {"slice", "nnnnTnnn"}, {"sprite", "nnnn"},
        {"display", "nnD"}, {"face", "nnnnn"}, {"item", "nnn"}, {"itemrow", "nnnnn"}, {"unit", "nnn"},
        {"status", "nnn"}, {"button", "nnB"}, {"number", "nnFn"}, {"gauge", "nnnnnncc"}, {"gaugeart", "nnnn"},
        {"forecast", "nnn"}, {"vgauge", "nnn"}, {"scrollbar", "nnnnnn"}, {"cursor", "nn"}, {"indicator", "nn"},
        {"arrow", "nn"}, {"pagearrow", "nn"}, {"more", "nn"}, {"list", "nnnn"}, {"row", "qq"},
        {"tabs", "nnnnnqqq"}, {"label", "nnnnqq"}, {"hints", "nnnn"}, {"hint", "Bq"}, {"set", "n"},
        /* as the examples use them: actor x y set anim, bar x y w h value max,
         * glow/rays/shockwave/slash/ring x y r colour, bolt x0 y0 x1 y1 colour,
         * popup x y value, say/window x y w h "text", the rest a rect */
        {"actor", "nnnn"}, {"bar", "nnnnnn"}, {"bloom", "nnnn"}, {"blur", "nnnn"}, {"bolt", "nnnnc"},
        {"desaturate", "nnnn"}, {"glow", "nnnc"}, {"ground", "nnnn"}, {"mosaic", "nnnn"}, {"particles", "nnnnP"},
        {"popup", "nnn"}, {"rays", "nnnc"}, {"ring", "nnnc"}, {"say", "nnnnq"}, {"scanlines", "nnnn"},
        {"shockwave", "nnnc"}, {"slash", "nnnc"}, {"theme", "M"}, {"vignette", "nnnn"}, {"window", "nnnnq"},
        {"zoom", "nnnnn"}, {"aberration", "nnnnn"}, {"speedlines", "nnnnc"}, {"tint", "nnnnc"}, {"shadow", "nnnn"},
        {"strip", "nnnnq"}, {"softextend", "nnnn"}, {"dialogue", "nnnnq"},
    };
    for (unsigned int i = 0; i < sizeof sigs / sizeof sigs[0]; i++)
        if (strcmp(cmd, sigs[i].cmd) == 0)
            return sigs[i].sig;
    return "";
}

static void image_args(Buf *b, int sane)
{
    const char *kind = KINDS[below((int)(sizeof KINDS / sizeof KINDS[0]))];
    bstr(b, kind);
    bstr(b, " ");
    if (!strcmp(kind, "texture")) {
        bstr(b, pick_texture());
        if (below(2)) bprintf(b, " %d", range(-1, 20));
    } else if (!strcmp(kind, "scene") || !strcmp(kind, "job") || !strcmp(kind, "node")) {
        tok_num(b, 0);
        if (below(3) == 0) bstr(b, " screen");
    } else if (!strcmp(kind, "ncsprite")) {
        bprintf(b, "%d %d", below(2) ? range(0, 0x60) : adv(), below(2) ? range(0, 40) : adv());
    } else if (!strcmp(kind, "tex")) {
        int n = kit_memtex_path_count();
        bstr(b, n > 0 && below(4) ? kit_memtex_path(below(n)) : "worldmap/99.tex");
    } else if (!strcmp(kind, "area")) {
        bprintf(b, "%d %u", below(2) ? range(-1, 22) : adv(), next32());
    } else if (!strcmp(kind, "cel")) {
        int n = kit_cel_path_count();
        bstr(b, n > 0 && below(4) ? kit_cel_path(below(n)) : "battle/none.bin");
        bprintf(b, " %d", below(2) ? range(-1, 30) : adv());
    } else if (!strcmp(kind, "frame")) {
        bprintf(b, "%d %d %d", below(2) ? range(-1, 330) : adv(), below(2) ? range(-1, 40) : adv(), range(-1, 20));
    } else if (!strcmp(kind, "maptex")) {
        /* REC TEX [VARIANT] */
        bprintf(b, "%d %d", below(2) ? range(-1, kit_map_count()) : adv(), below(2) ? range(-1, 8) : adv());
        if (below(2))
            bprintf(b, " %d", below(2) ? range(-1, 4) : adv());
    } else if (!strncmp(kind, "efx", 3)) {
        /* FILE (an index or a path) then TEX | INDEX | SPRITE FRAME */
        int n = kit_efx_count(), f = below(2) ? range(-1, n) : adv();
        const char *name = f >= 0 && f < n && kit_efx_name_count(f) > 0 ? kit_efx_name(f, 0) : NULL;
        if (below(3) == 0 && name)
            bprintf(b, "\"%s\"", name);
        else if (below(8) == 0)
            bstr(b, below(2) ? "\"effect/common/none.efx\"" : "effect/common/c_all_title.efx");
        else
            bprintf(b, "%d", f);
        bprintf(b, " %d", below(2) ? range(-1, 12) : adv());
        if (!strcmp(kind, "efxsprite") || !strcmp(kind, "efxoam") || below(4) == 0)
            bprintf(b, " %d", below(2) ? range(-1, 6) : adv());
    } else {
        bprintf(b, "%d %d", below(2) ? range(-1, 300) : adv(), range(-1, 20));
    }
    (void)sane;
}

static void gen_command(Buf *b, const char *cmd, int sane)
{
    bstr(b, cmd);
    if (!strcmp(cmd, "image")) {
        bstr(b, " ");
        tok_num(b, sane);
        bstr(b, " ");
        tok_num(b, sane);
        bstr(b, " ");
        image_args(b, sane);
    } else if (!strcmp(cmd, "layout")) {
        LayoutRef r = layouts[below(nlayouts)];
        if (below(8))
            bprintf(b, " %s %d", r.file, r.id);
        else
            bprintf(b, " %s %d", below(2) ? r.file : "../../x", adv());
        bstr(b, " ");
        tok_num(b, sane);
        bstr(b, " ");
        tok_num(b, sane);
    } else if (!strcmp(cmd, "clip") && below(4) == 0) {
        bstr(b, " off");
    } else if (!strcmp(cmd, "set")) {
        bprintf(b, " %d", below(4) ? range(0, 0x80) : adv());
    } else if ((!strcmp(cmd, "text") || !strcmp(cmd, "textbox") || !strcmp(cmd, "messagebox") ||
                !strcmp(cmd, "dialogue")) && below(4) == 0) {
        /* game text in place of the markup (kit_scene.h event=, book=) */
        for (int i = 0; i < 4; i++) {
            bstr(b, " ");
            tok_num(b, sane);
        }
        int book = below(2);
        bstr(b, book ? " book=" : " event=");
        tok_text_source(b, book);
        if (below(10) == 0) {
            bstr(b, " ");
            tok_quoted(b);
        }
    } else {
        const char *sig = signature(cmd);
        int n = (int)strlen(sig);
        if (!sane && below(3) == 0)
            n = below(n + 3);
        for (int i = 0; i < n; i++) {
            bstr(b, " ");
            tok_sig(b, i < (int)strlen(sig) ? sig[i] : '?', sane);
        }
    }
    int opts = below(3) ? below(4) : below(12);
    for (int i = 0; i < opts; i++) {
        bstr(b, " ");
        if (below(3) == 0)
            tok_flag(b);
        else if (!strcmp(cmd, "set") && below(2)) {
            static const char *const set_keys[] = {"show", "text", "number", "rect", "palette", "percent", "opacity",
                                                   "dim", "x", "y", "w", "h", "items", "select", "ink", "tint"};
            bprintf(b, "%s=", set_keys[below(16)]);
            if (below(5) == 0)
                tok_quoted(b);
            else
                tok_num(b, below(2));
        } else
            tok_option(b);
    }
}

/* A line of a scene: mostly real commands with plausible or adversarial
 * arguments, some token soup, some garbage. */
static void gen_line(Buf *b)
{
    int mode = below(10);
    if (below(12) == 0)
        bstr(b, below(2) ? "  " : "\t");
    if (mode < 7) {
        gen_command(b, COMMANDS[below(NCOMMANDS)], mode < 4);
    } else if (mode < 9) {
        if (below(3))
            bstr(b, COMMANDS[below(NCOMMANDS)]);
        else
            tok_word(b);
        for (int i = range(0, 14); i > 0; i--) {
            bstr(b, " ");
            tok_random(b);
        }
    } else {
        for (int i = range(0, 80); i > 0; i--) {
            char ch = (char)range(1, 255);
            if (ch == '\n')
                ch = ' ';
            bput(b, &ch, 1);
        }
    }
}

static void gen_block_body(Buf *b, const char *head)
{
    int rows = below(6) == 0 ? range(60, 120) : below(9);
    for (int i = 0; i < rows; i++) {
        bstr(b, "\n  ");
        if (!strcmp(head, "list"))
            gen_command(b, below(12) ? "row" : COMMANDS[below(NCOMMANDS)], below(2));
        else if (!strcmp(head, "hints"))
            gen_command(b, below(12) ? "hint" : "row", below(2));
        else
            gen_command(b, below(10) ? "set" : "row", below(2));
    }
}

static void gen_scene(Buf *b, int lines)
{
    bclear(b);
    for (int i = 0; i < lines; i++) {
        if (i)
            bstr(b, below(15) ? "\n" : below(2) ? "\r\n" : "\n\n");
        int k = below(10);
        if (k == 0) {
            static const char *const heads[] = {"list", "hints", "layout"};
            const char *head = heads[below(3)];
            gen_command(b, head, below(2));
            gen_block_body(b, head);
        } else if (k == 1 && below(3) == 0) {
            bstr(b, "# a comment \"with quotes");
        } else {
            gen_line(b);
        }
    }
    if (below(2))
        bstr(b, "\n");
}

/* ------------------------------------------------------- scene running */

static double slow_ms = 4000;

static void run_scene(const char *source, size_t length, UiRect clip, const char *what)
{
    input = source, input_len = length;
    char error[256];
    double t0 = now_ms();
    int r = kit_scene_draw(&cv, clip, source, next32() & 0xffff, error, below(4) ? (int)sizeof error : range(-2, 8));
    double ms = now_ms() - t0;
    CHECK(r >= 0, "%s returned %d", what, r);
    CHECK(ms < slow_ms, "%s took %.0f ms", what, ms);
    check_clip(allowed(clip), what);
}

static void scene_grammar(int iterations)
{
    Buf b = {0};
    for (int it = 0; it < iterations; it++) {
        begin("scene-grammar", it);
        gen_scene(&b, range(1, 10));
        run_scene(b.p, b.n, pick_clip(), "grammar scene");
    }
    free(b.p);
    input = NULL;
}

typedef struct {
    char *text;
    size_t n;
} File;

static File examples[16];
static int nexamples;

static void load_examples(const char *dir)
{
    DIR *d = dir ? opendir(dir) : NULL;
    struct dirent *e;
    char names[16][256];
    int n = 0;
    while (d && (e = readdir(d)) != NULL && n < 16) {
        size_t len = strlen(e->d_name);
        if (len > 4 && strcmp(e->d_name + len - 4, ".kit") == 0)
            snprintf(names[n++], sizeof names[0], "%s", e->d_name);
    }
    if (d)
        closedir(d);
    /* readdir order is the file system's: sort for determinism */
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(names[j], names[i]) < 0) {
                char t[256];
                memcpy(t, names[i], sizeof t), memcpy(names[i], names[j], sizeof t), memcpy(names[j], t, sizeof t);
            }
    for (int i = 0; i < n; i++) {
        char path[1024];
        snprintf(path, sizeof path, "%s/%s", dir, names[i]);
        FILE *f = fopen(path, "rb");
        if (!f)
            continue;
        Buf b = {0};
        char chunk[4096];
        size_t k;
        while ((k = fread(chunk, 1, sizeof chunk, f)) > 0)
            bput(&b, chunk, k);
        fclose(f);
        if (b.p)
            examples[nexamples++] = (File){b.p, b.n};
    }
}

static void mutate(Buf *b, const File *src)
{
    bclear(b);
    bput(b, src->text, src->n);
    int ops = range(1, 6);
    for (int k = 0; k < ops && b->n; k++) {
        size_t at = (size_t)below((int)b->n);
        switch (below(9)) {
        case 0: /* byte flips */
            for (int i = range(1, 20); i > 0; i--) {
                char ch = (char)range(1, 255);
                b->p[below((int)b->n)] = ch;
            }
            break;
        case 1: /* truncate */
            b->n = at, b->p[at] = 0;
            break;
        case 2: { /* duplicate a span */
            size_t len = (size_t)below((int)(b->n - at)) + 1;
            char *copy = malloc(len);
            memcpy(copy, b->p + at, len);
            for (int r = range(1, 8); r > 0; r--)
                bput(b, copy, len);
            free(copy);
            break;
        }
        case 3: { /* shuffle lines */
            char *lines[512];
            int nl = 0;
            char *dup = strdup(b->p);
            for (char *s = strtok(dup, "\n"); s && nl < 512; s = strtok(NULL, "\n"))
                lines[nl++] = s;
            for (int i = nl - 1; i > 0; i--) {
                int j = below(i + 1);
                char *t = lines[i];
                lines[i] = lines[j], lines[j] = t;
            }
            Buf out = {0};
            for (int i = 0; i < nl; i++) {
                bstr(&out, lines[i]);
                bstr(&out, "\n");
            }
            bclear(b);
            if (out.p)
                bput(b, out.p, out.n);
            free(out.p);
            free(dup);
            break;
        }
        case 4: { /* replace a number with an adversarial one */
            for (size_t i = at; i < b->n; i++)
                if (b->p[i] >= '0' && b->p[i] <= '9') {
                    size_t j = i;
                    while (j < b->n && b->p[j] >= '0' && b->p[j] <= '9')
                        j++;
                    Buf num = {0};
                    tok_num(&num, 0);
                    Buf out = {0};
                    bput(&out, b->p, i);
                    bput(&out, num.p, num.n);
                    bput(&out, b->p + j, b->n - j);
                    bclear(b);
                    bput(b, out.p, out.n);
                    free(out.p), free(num.p);
                    break;
                }
            break;
        }
        case 5: { /* insert a token */
            Buf t = {0}, out = {0};
            bstr(&t, " ");
            tok_random(&t);
            bput(&out, b->p, at);
            bput(&out, t.p, t.n);
            bput(&out, b->p + at, b->n - at);
            bclear(b);
            bput(b, out.p, out.n);
            free(out.p), free(t.p);
            break;
        }
        case 6: { /* delete a span */
            size_t len = (size_t)below((int)(b->n - at)) + 1;
            memmove(b->p + at, b->p + at + len, b->n - at - len + 1);
            b->n -= len;
            break;
        }
        case 7: { /* remove a quote or brace */
            for (size_t i = at; i < b->n; i++)
                if (b->p[i] == '"' || b->p[i] == '}' || b->p[i] == '{') {
                    b->p[i] = below(2) ? ' ' : '{';
                    break;
                }
            break;
        }
        default: { /* insert a generated line */
            Buf t = {0}, out = {0};
            bstr(&t, "\n");
            gen_line(&t);
            bstr(&t, "\n");
            while (at > 0 && b->p[at - 1] != '\n')
                at--;
            bput(&out, b->p, at);
            bput(&out, t.p, t.n);
            bput(&out, b->p + at, b->n - at);
            bclear(b);
            bput(b, out.p, out.n);
            free(out.p), free(t.p);
            break;
        }
        }
    }
}

static void scene_mutations(int per_file)
{
    Buf b = {0};
    for (int f = 0; f < nexamples; f++) {
        begin("scene-example", f);
        run_scene(examples[f].text, examples[f].n, CLIP, "example scene");
        for (int it = 0; it < per_file; it++) {
            begin("scene-mutate", f * 100000 + it);
            mutate(&b, &examples[f]);
            run_scene(b.p ? b.p : "", b.n, pick_clip(), "mutated example");
        }
    }
    free(b.p);
    input = NULL;
}

static void scene_random_bytes(int iterations)
{
    for (int it = 0; it < iterations; it++) {
        begin("scene-bytes", it);
        int n = below(4) ? range(0, 600) : range(600, 5000);
        char *p = malloc((size_t)n + 1);
        int printable = below(2);
        for (int i = 0; i < n; i++)
            p[i] = printable ? (below(12) == 0 ? '\n' : (char)range(32, 126)) : (char)range(1, 255);
        p[n] = 0;
        run_scene(p, (size_t)n, pick_clip(), "random bytes");
        free(p);
    }
    input = NULL;
}

/* Fixed edge cases: sizes at the parser's limits, pathological geometry. */
static void scene_boundaries(void)
{
    static const char *const fixed[] = {
        "origin 2147483647 2147483647\nfill 1 1 10 10 #ffffff",
        "origin -2147483648 -2147483648\nfill -1 -1 10 10 #ffffff\ntext -5 -5 100 16 \"hi\"",
        "fill 2147483647 2147483647 2147483647 2147483647 #ff0000",
        "fill -2147483648 -2147483648 2147483647 2147483647 #ff0000",
        "fill 0 0 2147483647 2147483647 #ff0000",
        "gradient 0 0 2147483647 10 #ff0000 #00ff00 horizontal",
        "gradient 0 0 10 2147483647 #ff0000 #00ff00",
        "gradient -2147483648 0 2147483647 10 #ff0000 #00ff00 horizontal smooth",
        "outline -2147483648 -2147483648 2147483647 2147483647 #ff0000 t=1073741824",
        "outline 0 0 2147483647 2147483647 #ff0000 t=2147483647",
        "line -2000000000 0 2000000000 5 #ffffff",
        "line -2147483648 -2147483648 2147483647 2147483647 #ffffff",
        "line 0 0 0 2147483647 #ffffff",
        "dim -2147483648 0 2147483647 360 alpha=2147483647",
        "brightness 0 0 2147483647 2147483647 -2147483648",
        "brightness -2147483648 -2147483648 2147483647 2147483647 2147483647",
        "frame 0 0 2147483647 2147483647",
        "frame -2147483648 -2147483648 100 100 scale=2147483647",
        "frame 1000000 1000000 100 100",
        "frame 100 100 100 100 scale=-2147483648 title=2147483647 title2=-2147483648 alpha=2147483647",
        "message 2147483647 0 2147483647",
        "message -2147483648 -2147483648 -2147483648 right",
        "messagebox 0 0 2147483647 2147483647 \"hi\" width=2147483647 placement=3 face=1",
        "messagebox -2147483648 -2147483648 2147483647 2147483647 \"hi\" placement=-1 reveal=-2147483648",
        "textbox -2147483648 -2147483648 2147483647 2147483647 \"x\" title=5",
        "textbox 0 0 2147483647 2147483647 \"x\" modal",
        "text 0 0 2147483647 2147483647 \"hello\" wrap align=center valign=bottom",
        "text -2147483648 -2147483648 2147483647 2147483647 \"hello\" align=right shadow alpha=100",
        "text 200 150 0 0 \"hello\" wrap",
        "piece 2147483647 2147483647 com_figure 0 w=2147483647 h=2147483647",
        "piece -2147483648 0 com_figure 2147483647",
        "slice 0 0 2147483647 2147483647 win_sys_1 1 2147483647 2147483647",
        "slice 0 0 100 20 win_sys_1 1 1073741824 1073741824",
        "slice -2147483648 0 2147483647 20 com_figure 0 1 1 vertical",
        "backdrop -1000000000 -1000000000 2000000000 2000000000 com_key mode=tile",
        "backdrop -2147483648 -2147483648 2147483647 2147483647 com_key mode=mirror",
        "backdrop 0 0 2147483647 2147483647 com_key mode=extend",
        "backdrop 0 0 2147483647 2147483647 com_key mode=cover",
        "backdrop 0 0 2147483647 1 com_key mode=contain",
        "backdrop 2147483647 2147483647 2147483647 2147483647 com_key mode=tile at=bottomright",
        "image -2147483648 -2147483648 texture com_key w=2147483647 h=2147483647 mode=tile",
        "image 0 0 texture com_key w=2147483647 h=2147483647 mode=mirror",
        "image 0 0 glyph 2147483647 2147483647",
        "image 0 0 scene 2147483647 screen",
        "image 0 0 frame -2147483648 -2147483648 -2147483648",
        "sprite 2147483647 2147483647 2147483647 2147483647 tick=-1 direction=-2147483648",
        "sprite 300 200 0 0 tick=2147483647 palette=2147483647",
        "display 2147483647 2147483647 2147483647",
        "display 0 0 Title_Quest fit=cover w=2147483647 h=2147483647",
        "display -2147483648 -2147483648 Title_Quest fit=integer",
        "display 300 180 bt_num number=2147483647 variant=-2147483648 tick=2147483647",
        "face -2147483648 -2147483648 2147483647 2147483647 1",
        "face 0 0 64 96 2147483647 flip center",
        "itemrow 2147483647 0 2147483647 16 -2147483648",
        "number 0 0 large 2147483647 digits=2147483647 spacing=2147483647 align=right",
        "number -2147483648 0 party -1 digits=-2147483648 spacing=-2147483648 align=center",
        "gauge 0 0 2147483647 10 2147483647 1 #ff0000 #00ff00",
        "gauge 0 0 100 10 -2147483648 -2147483648 #ff0000 #00ff00",
        "gaugeart -2147483648 0 2147483647 2147483647",
        "gaugeart 100 100 2147483647 50",
        "forecast 2147483647 2147483647 2147483647",
        "vgauge -2147483648 -2147483648 -2147483648 palette=2147483647",
        "scrollbar 0 0 2147483647 2147483647 2147483647 2147483647",
        "scrollbar 0 0 100 1 -2147483648 2147483647",
        "scrollbar 0 0 100 2147483647 1 -2147483648",
        "scrollbar 2147483647 2147483647 2147483647 0 0 0",
        "cursor 2147483647 2147483647\ncursor -2147483648 -2147483648 grid",
        "indicator 2147483647 -2147483648 selected disabled palette=2147483647",
        "more -2147483648 2147483647\narrow 2147483647 0 down\npagearrow -2147483648 0 left",
        "tabs 0 0 2147483647 2147483647 2147483647 \"a\" \"b\"",
        "tabs 2147483647 0 100 16 0 \"a\" \"b\" \"c\"",
        "label 2147483647 2147483647 2147483647 2147483647 \"a\" \"b\" ink=2147483647",
        "list 0 0 2147483647 2147483647 selected=2147483647 first=-2147483648 visible=2147483647",
        "list 100 100 200 2147483647\n row \"a\"\n row \"b\"",
        "list -2147483648 -2147483648 2147483647 2147483647 header=1\n row \"a\"",
        "list 100 100 200 100 header=2 first=2147483647\n row \"a\" \"b\" icon=2147483647",
        "list 100 100 200 100",
        "hints 0 0 2147483647 16\n hint A \"a\"\n hint B \"b\"",
        "hints -2147483648 0 2147483647 16 left\n hint A \"a\"",
        "hints 0 340 640 16",
        "row \"orphan\"\nhint A \"orphan\"\nset 1 show=1",
        "anchor 2147483647 2147483647 bottomright 2147483647 2147483647\nfill 0 0 10 10 #ffffff",
        "anchor -2147483648 -2147483648 center\nfill 0 0 10 10 #ffffff",
        "ds bottomright -2147483648 -2147483648\nfill 0 0 10 10 #ffffff",
        "clip -2147483648 -2147483648 2147483647 2147483647\nfill 0 0 640 360 #ffffff\nclip off",
        "clip 2147483647 2147483647 2147483647 2147483647\nfill 0 0 640 360 #ffffff",
        "layout Data 0 2147483647 2147483647",
        "layout Data 0 -2147483648 -2147483648 origin",
        "layout Data 0 0 0 fit=cover w=2147483647 h=2147483647",
        "layout Data 0 0 0 fit=stretch w=1 h=2147483647 at=bottomright",
        "layout nonexistent 0 0 0\n set 1 show=1",
        "layout Data 2147483647 0 0",
        "layout ../../../../etc/passwd 0 0 0",
        "",
        "\n\n\n",
        "#",
        "\"",
        "fill",
        "fill \"",
        "text 0 0 100 16 \"",
        "text 0 0 100 16 \"\\",
        "text 0 0 100 16 \"{msg:24107}{msg:24107}{msg:24107}{msg:24107}{msg:24107}{msg:24107}\" wrap",
        "text 0 0 100 16 \"{page}{page}{page}\" reveal=2147483647 page=-1",
        /* map and effect pictures, game text (kit_scene.h) */
        "image 2147483647 2147483647 maptex 0 0 0",
        "image -2147483648 -2147483648 maptex 0 0 0 w=2147483647 h=2147483647 mode=tile",
        "image 0 0 maptex 2147483647 2147483647 2147483647",
        "image 0 0 maptex -2147483648 -2147483648 -2147483648",
        "image 0 0 efxtex 2147483647 2147483647",
        "image 0 0 efxtex -2147483648 0",
        "image 0 0 efxtex \"effect/common/c_all_title.efx\" 4 w=2147483647 h=2147483647 mode=mirror",
        "image -2147483648 0 efxsprite \"effect/common/c_all_title.efx\" 8 2147483647",
        "image 0 0 efxsprite \"effect/common/c_all_title.efx\" -2147483648 0",
        "image 0 0 efxoam 0 2147483647 -2147483648",
        "image 0 0 efxbg 2147483647 0 w=1 h=2147483647 mode=cover",
        "image 0 0 efxbg \"\" 0",
        "image 0 0 efxtex \"../../../../etc/passwd\" 0",
        "text 0 0 2147483647 2147483647 event=2147483647:2147483647 wrap",
        "text -2147483648 -2147483648 2147483647 2147483647 event=0:0 wrap reveal=2147483647",
        "textbox 0 0 2147483647 2147483647 book=quest:2147483647:2147483647",
        "messagebox -2147483648 -2147483648 2147483647 2147483647 book=notice:0:0 width=2147483647",
        "dialogue 0 0 2147483647 2147483647 event=-2147483648:-2147483648 face=1",
        "dialogue 0 0 640 360 book=rumor:0:0 page=2147483647 reveal=-2147483648",
        "text 0 0 100 16 event=99999999999999999999:0",
        "text 0 0 100 16 event=0:0 book=quest:0:0",
    };
    int it = 0;
    for (unsigned int i = 0; i < sizeof fixed / sizeof fixed[0]; i++) {
        begin("scene-fixed", it++);
        run_scene(fixed[i], strlen(fixed[i]), CLIP, "fixed scene");
        begin("scene-fixed-all", it++);
        run_scene(fixed[i], strlen(fixed[i]), KIT_ALL, "fixed scene (whole canvas)");
    }
    /* layout sets that grow lists and move elements, on every layout found */
    Buf b = {0};
    for (int k = 0; k < nlayouts; k++) {
        begin("scene-layout-set", k);
        LayoutRef r = layouts[k];
        bclear(&b);
        bprintf(&b, "layout %s %d %d %d\n", r.file, r.id, range(-50, 300), range(-50, 200));
        for (int id = 0; id < 0x50; id++)
            bprintf(&b, " set %d items=%d select=%d show=1 percent=%d x=%d w=%d h=%d text=\"{msg:24107}\"\n", id,
                    below(2) ? INT_MAX : range(0, 50), below(2) ? INT_MAX : range(-2, 60), range(-5, 120), adv(),
                    adv(), adv());
        run_scene(b.p, b.n, CLIP, "layout with adversarial sets");
    }
    /* lines at the parser's limits */
    static const int lengths[] = {1022, 1023, 1024, 1025, 4000};
    for (unsigned int i = 0; i < sizeof lengths / sizeof lengths[0]; i++) {
        begin("scene-long-line", (int)i);
        bclear(&b);
        bstr(&b, "text 200 120 240 120 \"");
        while (b.n < (size_t)lengths[i] - 1)
            bstr(&b, "W");
        bstr(&b, "\"");
        run_scene(b.p, b.n, CLIP, "long line");
    }
    static const int tokens[] = {47, 48, 49, 100, 600};
    for (unsigned int i = 0; i < sizeof tokens / sizeof tokens[0]; i++) {
        begin("scene-tokens", (int)i);
        bclear(&b);
        bstr(&b, "tabs 200 120 240 16 1");
        for (int k = 0; k < tokens[i]; k++)
            bstr(&b, " \"t\"");
        bstr(&b, "\nfill 200 120 10 10 #ff0000");
        for (int k = 0; k < tokens[i]; k++)
            bstr(&b, " x=1");
        run_scene(b.p, b.n, CLIP, "many tokens");
    }
    static const int rows[] = {63, 64, 65, 200};
    for (unsigned int i = 0; i < sizeof rows / sizeof rows[0]; i++) {
        begin("scene-rows", (int)i);
        bclear(&b);
        bstr(&b, "list 200 120 240 120 selected=70 visible=3\n");
        for (int k = 0; k < rows[i]; k++)
            bprintf(&b, " row \"r%d\" \"v\" icon=%d\n", k, k);
        bstr(&b, "hints 200 300 240 16\n");
        for (int k = 0; k < rows[i]; k++)
            bprintf(&b, " hint %s \"h%d\"\n", WORDS[32 + k % 12], k);
        run_scene(b.p, b.n, CLIP, "many rows");
    }
    static const int text_lengths[] = {191, 192, 193, 511, 512, 513, 1023, 1024, 2047, 2048, 2049};
    for (unsigned int i = 0; i < sizeof text_lengths / sizeof text_lengths[0]; i++) {
        begin("scene-text-length", (int)i);
        bclear(&b);
        bstr(&b, "textbox 200 120 240 120 \"");
        for (int k = 0; k < text_lengths[i] / 10; k++)
            bstr(&b, "{msg:24107}");
        bstr(&b, "\"\nmessagebox 200 120 240 120 \"");
        for (int k = 0; k < text_lengths[i] / 10; k++)
            bstr(&b, "{msg:11001}");
        bstr(&b, "\"\nlabel 200 120 240 16 \"");
        for (int k = 0; k < text_lengths[i] / 10; k++)
            bstr(&b, "{msg:11002}");
        bstr(&b, "\" \"x\"");
        run_scene(b.p, b.n, CLIP, "long text");
    }
    /* the error buffer at every small size, NULL arguments */
    begin("scene-error", 0);
    for (int size = -2; size < 12; size++) {
        char *error = malloc(size > 0 ? (size_t)size : 1);
        int r = kit_scene_draw(&cv, CLIP, "bogus line that fails\nfill", 0, error, size);
        CHECK(r == 2, "two failing lines report 2 (got %d) at error size %d", r, size);
        if (size > 0)
            CHECK(memchr(error, 0, (size_t)size) != NULL, "error is terminated at size %d", size);
        free(error);
        check_clip(allowed(CLIP), "error case");
    }
    CHECK(kit_scene_draw(NULL, CLIP, "fill 0 0 1 1 #ffffff", 0, NULL, 0) == -1, "NULL canvas");
    CHECK(kit_scene_draw(&cv, CLIP, NULL, 0, NULL, 0) == -1, "NULL source");
    CHECK(kit_scene_draw_file(&cv, CLIP, NULL, 0, NULL, 0) == -1, "NULL path");
    CHECK(kit_scene_draw_file(&cv, CLIP, "/nonexistent/x.kit", 0, NULL, 0) == -1, "missing file");
    CHECK(kit_scene_draw_file(&cv, CLIP, "/", 0, NULL, 0) <= 0, "directory");
    check_clip(allowed(CLIP), "NULL args");
    free(b.p);
    input = NULL;
}

/* ------------------------------------------------------- primitives */

static unsigned int img_px[3][64];
static UiImage small_images[3];
static UiImage pick_image_real;

static const UiImage *pick_image(void)
{
    int k = below(5);
    if (k < 3)
        return &small_images[k];
    if (k == 3 && pick_image_real.px)
        return &pick_image_real;
    return below(2) ? NULL : &small_images[0];
}

static void init_images(void)
{
    static const int dims[3][2] = {{1, 1}, {3, 2}, {8, 8}};
    for (int i = 0; i < 3; i++) {
        for (int k = 0; k < 64; k++)
            img_px[i][k] = k % 3 ? UI_RGBA(200, 100, 50, 255) : UI_RGBA(20, 10, 5, 128);
        small_images[i] = (UiImage){dims[i][0], dims[i][1], img_px[i]};
    }
    if (art_ui_texture("com_key", &pick_image_real) != 0)
        pick_image_real = (UiImage){0, 0, NULL};
}

static KitPaint adv_paint(void)
{
    KitPaint p = kit_paint();
    if (below(2)) {
        p.tint = below(2) ? next32() : 0xffffffffu;
        p.alpha = below(2) ? range(-10, 300) : adv();
        p.flip = below(2) ? range(0, 3) : adv();
    }
    return p;
}

#define CASE(name, n) for (int it_ = 0; it_ < (n) && (begin(name, it_), 1); it_++)

static void prim_draw(int n)
{
    CASE("kit_blit", n) {
        UiRect clip = pick_clip();
        kit_blit(&cv, clip, adv_rect(), pick_image(), below(3) ? (UiRect){0, 0, 0, 0} : adv_rect(), adv_paint());
        check_clip(allowed(clip), "kit_blit");
    }
    CASE("kit_image", n) {
        UiRect clip = pick_clip();
        kit_image(&cv, clip, adv(), adv(), pick_image(), adv_paint());
        kit_image_centered(&cv, clip, adv_rect(), pick_image(), adv_paint());
        check_clip(allowed(clip), "kit_image");
    }
    CASE("kit_nine", n) {
        UiRect clip = pick_clip();
        kit_nine(&cv, clip, adv_rect(), pick_image(), below(2) ? (UiRect){0, 0, 3, 2} : adv_rect(),
                 below(2) ? range(-1, 4) : adv(), range(0, 63), adv_paint());
        check_clip(allowed(clip), "kit_nine");
    }
    CASE("kit_fill", n) {
        UiRect clip = pick_clip();
        kit_fill(&cv, clip, adv_rect(), next32());
        kit_outline(&cv, clip, adv_rect(), adv(), next32() | 0xff000000u);
        kit_dim(&cv, clip, adv_rect(), adv());
        kit_brightness(&cv, clip, adv_rect(), adv());
        check_clip(allowed(clip), "kit_fill/outline/dim/brightness");
    }
    CASE("kit_gradient", n) {
        UiRect clip = pick_clip();
        double t0 = now_ms();
        kit_gradient(&cv, clip, adv_rect(), next32(), next32(), below(2), below(2));
        CHECK(now_ms() - t0 < slow_ms, "kit_gradient slow");
        check_clip(allowed(clip), "kit_gradient");
    }
    CASE("kit_line", n) {
        UiRect clip = pick_clip();
        double t0 = now_ms();
        kit_line(&cv, clip, adv(), adv(), adv(), adv(), next32() | 0xff000000u);
        CHECK(now_ms() - t0 < slow_ms, "kit_line slow");
        check_clip(allowed(clip), "kit_line");
    }
    /* in-range lines: pixel-identical to the int Bresenham kit_line had
     * before it was made overflow-safe (opaque colour, so no blending) */
    CASE("kit_line reference", n) {
        UiRect clip = below(3) ? KIT_ALL : pick_clip();
        int x0 = range(-3000, 3000), y0 = range(-3000, 3000), x1 = range(-3000, 3000), y1 = range(-3000, 3000);
        if (below(4) == 0)
            x1 = x0 + range(-3, 3), y1 = y0 + range(-3, 3);
        unsigned int rgba = next32() | 0xff000000u;
        kit_line(&cv, clip, x0, y0, x1, y1, rgba);
        canvas_clear(&other, SENTINEL);
        UiRect k = allowed(clip);
        int dx = abs(x1 - x0), dy = -abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, err = dx + dy;
        for (long guard = 0; guard < 4L * (UI_W + UI_H) + dx - dy; guard++) {
            if (x0 >= k.x && y0 >= k.y && x0 < k.x + k.w && y0 < k.y + k.h)
                other.px[y0][x0] = rgba;
            if (x0 == x1 && y0 == y1)
                break;
            int e2 = 2 * err;
            if (e2 >= dy)
                err += dy, x0 += sx;
            if (e2 <= dx)
                err += dx, y0 += sy;
        }
        CHECK(memcmp(&cv, &other, sizeof cv) == 0, "kit_line differs from the reference Bresenham");
        sentinel_all();
    }
    CASE("kit_layer", n / 4) {
        UiRect r = adv_rect();
        canvas_clear(&other, below(2) ? 0 : UI_RGBA(10, 20, 30, 200));
        kit_layer(&cv, r, &other, adv());
        check_clip(allowed(r), "kit_layer");
    }
    CASE("kit_bitmap", n) {
        KitBitmap b;
        UiRect r = adv_rect();
        if (kit_bitmap_from(&b, pick_image(), below(2) ? (UiRect){0, 0, 0, 0} : adv_rect(), adv_paint()) == 0)
            CHECK(b.img.w > 0 && b.img.h > 0 && b.px, "bitmap_from gives an image");
        kit_bitmap_free(&b);
        if (kit_bitmap_grab(&b, &cv, r) == 0)
            CHECK(b.img.w > 0 && b.img.w <= UI_W && b.img.h > 0 && b.img.h <= UI_H, "grab inside the canvas");
        kit_bitmap_free(&b);
        if (kit_bitmap_new(&b, adv(), adv()) == 0)
            CHECK(b.px != NULL, "bitmap_new");
        kit_bitmap_free(&b);
        kit_bitmap_free(NULL);
        UiRect o = kit_opaque_bounds(pick_image(), below(2) ? (UiRect){0, 0, 0, 0} : adv_rect());
        CHECK(o.w >= 0 && o.h >= 0, "opaque bounds");
        (void)kit_rgba(adv(), adv(), adv(), adv());
        (void)kit_fade(next32(), adv());
        (void)kit_tint(next32(), next32());
        (void)kit_inset(adv_rect(), adv());
        (void)kit_hit(adv_rect(), adv(), adv());
    }
    CASE("kit_paper", n / 4) {
        UiRect clip = pick_clip();
        const UiImage *img = pick_image();
        double t0 = now_ms();
        kit_parchment(below(8) ? &cv : NULL, clip, adv_rect(), img, below(2) ? (UiRect){0, 0, 3, 2} : adv_rect(), next32());
        kit_feather(below(8) ? &cv : NULL, clip, adv(), adv(), img, below(2) ? (UiRect){0, 0, 0, 0} : adv_rect(), adv());
        (void)kit_ring_mean(img, adv_rect(), adv());
        CHECK(now_ms() - t0 < slow_ms, "kit_paper slow");
        check_clip(allowed(clip), "kit_parchment/kit_feather");
    }
    begin("kit_png", 0);
    CHECK(kit_write_png(NULL, "/dev/null") != 0, "png of NULL");
    CHECK(kit_write_png(&small_images[1], NULL) != 0, "png to NULL");
    CHECK(kit_canvas_write_png(&cv, (UiRect){INT_MAX, INT_MAX, INT_MAX, INT_MAX}, "/dev/null") != 0, "png of nothing");
    CHECK(kit_canvas_write_png_scaled(&cv, (UiRect){0, 0, 4, 4}, INT_MAX, "/dev/null") != 0, "png at a huge scale");
    CHECK(kit_canvas_write_png_scaled(&cv, (UiRect){INT_MIN, INT_MIN, INT_MAX, INT_MAX}, 2, "/dev/null") != 0,
          "png scaled of nothing");
}

static KitFrame adv_frame(void)
{
    KitFrame f = kit_frame_default();
    if (below(3)) {
        f.palette = below(2) ? range(-2, 20) : adv();
        f.color = below(2) ? 0 : next32();
        f.alpha = below(2) ? range(-1, 40) : adv();
        f.scale = below(2) ? range(-10, 0x2000) : adv();
        f.title = below(2) ? range(-1, 20) : adv();
        f.title2 = below(2) ? range(-1, 20) : adv();
    }
    return f;
}

static void prim_window(int n)
{
    CASE("kit_frame", n) {
        UiRect clip = pick_clip();
        KitFrame f = adv_frame();
        KitFrameStyle style = (KitFrameStyle)(below(4) ? range(0, KIT_FRAME_COUNT - 1) : adv());
        kit_frame(&cv, clip, adv_rect(), style, below(5) ? &f : NULL);
        (void)kit_frame_content(adv_rect(), style);
        int w, h;
        kit_frame_border(style, below(2) ? &w : NULL, below(2) ? &h : NULL);
        (void)kit_frame_preset(adv());
        (void)kit_window(&cv, clip, adv_rect(), style, below(5) ? &f : NULL, below(4) == 0);
        check_clip(allowed(clip), "kit_frame/kit_window");
    }
    CASE("kit_window_parts", n) {
        UiRect clip = pick_clip();
        KitFrame f = adv_frame();
        kit_message_frame(&cv, clip, adv(), adv(), adv(), below(2), below(3) ? &f : NULL);
        kit_list_header_strip(&cv, clip, adv_rect(), below(3) ? &f : NULL);
        kit_list_header_signal(&cv, clip, adv_rect(), below(3) ? &f : NULL);
        kit_window_title(&cv, clip, adv_rect(), adv(), (KitFrameStyle)range(-1, 6), adv());
        kit_window_title(NULL, clip, adv_rect(), range(-1, 20), KIT_FRAME_LIST, 0);
        kit_choice_indicator(&cv, clip, adv(), adv(), adv(), adv(), adv());
        kit_more_marker_draw(&cv, clip, adv(), adv(), adv(), adv(), adv(), next32());
        kit_more_marker_at(&cv, clip, adv(), adv(), next32());
        kit_screen_dim(&cv, clip, adv_rect(), adv());
        kit_screen_overlay(&cv, clip, adv_rect(), adv());
        check_clip(allowed(clip), "window parts");
    }
    CASE("kit_scrollbar", n) {
        UiRect clip = pick_clip();
        int x = adv(), y = adv(), h = adv();
        kit_scrollbar(&cv, clip, x, y, h, adv(), adv(), adv(), adv(), adv());
        kit_scrollbar_colors(&cv, clip, adv(), adv(), adv(), adv(), adv(), adv(), next32(), next32());
        UiRect up, track, down;
        kit_scrollbar_hits(x, y, h, below(2) ? &up : NULL, &track, below(2) ? &down : NULL);
        check_clip(allowed(clip), "kit_scrollbar");
    }
    begin("kit_window_title_count", 0);
    CHECK(kit_window_title_count() >= 0, "title count");
}

static const char *adv_markup(Buf *b)
{
    bclear(b);
    if (below(10) == 0)
        return NULL;
    tok_markup(b, range(0, 6));
    return b->p ? b->p : "";
}

static void prim_widgets(int n)
{
    Buf m1 = {0}, m2 = {0};
    CASE("kit_message_window", n) {
        UiRect clip = pick_clip();
        KitMessage m = {adv(), below(2) ? range(0, 300) : adv(), below(2), adv(), below(2), adv(), next32(),
                        adv(), adv()};
        unsigned char bytes[64];
        for (int i = 0; i < 64; i++)
            bytes[i] = (unsigned char)next32();
        bytes[63] = 0;
        kit_message_window(&cv, clip, adv_rect(), below(5) ? bytes : NULL, below(2) ? range(-1, 64) : INT_MIN,
                           below(4) ? &m : NULL);
        kit_message_window_markup(&cv, clip, adv_rect(), adv_markup(&m1), below(4) ? &m : NULL);
        check_clip(allowed(clip), "kit_message_window");
    }
    CASE("kit_text_box", n) {
        UiRect clip = pick_clip();
        KitBox box = kit_box_default();
        if (below(2)) {
            box.style = (KitFrameStyle)(below(3) ? range(0, 4) : adv());
            box.frame = adv_frame();
            box.centered = below(2), box.modal = below(5) == 0;
            box.reveal = adv(), box.page = adv(), box.tick = next32(), box.open = adv(), box.ink = adv();
        }
        unsigned char bytes[64];
        int len = kit_text_encode(adv_markup(&m1), bytes, sizeof bytes);
        kit_text_box(&cv, clip, adv_rect(), bytes, len, below(4) ? &box : NULL);
        kit_text_box_markup(&cv, clip, adv_rect(), adv_markup(&m2), below(4) ? &box : NULL);
        kit_text_box_in(&cv, clip, adv_rect(), bytes, len, below(4) ? &box : NULL);
        check_clip(allowed(clip), "kit_text_box");
    }
    CASE("kit_list_window", n) {
        UiRect clip = pick_clip();
        int count = below(3) ? range(0, 12) : range(0, 80);
        KitRow *rows = calloc((size_t)count + 1, sizeof *rows);
        char labels[80][64];
        for (int i = 0; i < count; i++) {
            bclear(&m1);
            tok_markup(&m1, range(0, 2));
            snprintf(labels[i], sizeof labels[i], "%s", m1.p ? m1.p : "");
            rows[i] = (KitRow){labels[i], below(3) ? NULL : "x99", below(4) == 0, below(2) ? -1 : adv()};
        }
        KitList l = kit_list_default();
        UiRect *hits = calloc((size_t)count + 1, sizeof *hits);
        if (below(3)) {
            l.style = (KitFrameStyle)(below(3) ? range(0, 4) : adv());
            l.frame = adv_frame();
            l.selected = adv(), l.first = adv(), l.visible = adv(), l.header = adv();
            l.scrollbar = below(2), l.modal = below(6) == 0, l.row_h = below(2) ? 0 : adv();
            l.hits = below(2) ? hits : NULL;
        }
        double t0 = now_ms();
        kit_list_window(&cv, clip, adv_rect(), rows, count, below(5) ? &l : NULL);
        CHECK(now_ms() - t0 < slow_ms, "kit_list_window slow");
        UiRect s = kit_list_window_size(rows, count, adv(), (KitFrameStyle)range(-1, 6));
        CHECK(s.w >= 0 && s.h >= 0 || count == 0, "list size");
        kit_list_window(&cv, clip, adv_rect(), NULL, 0, NULL);
        free(rows);
        free(hits);
        check_clip(allowed(clip), "kit_list_window");
    }
    CASE("kit_bars", n) {
        UiRect clip = pick_clip();
        kit_select_bar(&cv, clip, adv_rect(), next32());
        kit_gauge(&cv, clip, adv_rect(), below(2) ? adv() : LONG_MAX, below(2) ? adv() : LONG_MIN, next32(), next32());
        kit_gauge_art(&cv, clip, adv(), adv(), adv(), adv());
        kit_forecast_bar(&cv, clip, adv(), adv(), adv());
        kit_vertical_gauge(&cv, clip, adv(), adv(), adv(), adv());
        (void)kit_select_color(adv());
        check_clip(allowed(clip), "bars");
    }
    CASE("kit_number", n) {
        UiRect clip = pick_clip();
        KitNumber num = {adv(), below(2), adv(), adv(), adv(), adv_paint()};
        long values[] = {0, 7, 123456, -1, LONG_MAX, LONG_MIN, (long)adv()};
        kit_number(below(8) ? &cv : NULL, clip, adv(), adv(), (KitDigits)(below(3) ? range(0, 5) : adv()),
                   values[below(7)], below(4) ? &num : NULL);
        check_clip(allowed(clip), "kit_number");
    }
    CASE("kit_pictures", n) {
        UiRect clip = pick_clip(), r = adv_rect();
        kit_face(&cv, clip, r, below(2) ? range(-1, 300) : adv(), below(2), adv(), adv_paint());
        check_clip(both(clip, allowed(r)), "kit_face (clipped to R)");
        kit_unit_picture(&cv, clip, adv(), adv(), below(2) ? range(-1, 400) : adv(), next32(), adv_paint());
        kit_item_icon(&cv, clip, adv(), adv(), below(2) ? range(-1, 800) : adv(), adv_paint());
        KitTextStyle st = kit_text_style(adv(), adv());
        kit_item_row(&cv, clip, adv_rect(), below(2) ? range(-1, 800) : adv(), below(2) ? &st : NULL);
        kit_status_icon(&cv, clip, adv(), adv(), adv(), adv_paint());
        const char *tex = below(5) ? pick_texture() : NULL;
        if (tex) {
            kit_sprite(&cv, clip, adv(), adv(), tex, adv(), adv(), adv_paint());
            kit_sprite_fit(&cv, clip, adv_rect(), tex, adv(), adv(), adv_paint());
            kit_three_slice(&cv, clip, adv_rect(), tex, adv(), adv(), adv(), adv(), below(2), adv_paint());
            kit_three_slice(&cv, clip, adv_rect(), tex, range(0, 4), 0, range(-1, 8), range(-1, 8), below(2),
                            adv_paint());
        }
        check_clip(allowed(clip), "pictures");
    }
    CASE("kit_cursors", n) {
        UiRect clip = pick_clip();
        kit_sword_cursor(&cv, clip, adv(), adv(), next32());
        kit_grid_cursor(&cv, clip, adv(), adv(), next32());
        kit_scroll_arrow(&cv, clip, adv(), adv(), adv());
        kit_page_arrow(&cv, clip, adv(), adv(), adv());
        check_clip(allowed(clip), "cursors");
    }
    CASE("kit_buttons", n) {
        UiRect clip = pick_clip();
        UiGlyph g = (UiGlyph)(below(3) ? range(0, UI_GLYPH_COUNT - 1) : range(-3, UI_GLYPH_COUNT + 3));
        UiDevice d = (UiDevice)range(0, 1);
        UiPadLayout p = (UiPadLayout)range(0, UI_PAD_COUNT - 1);
        kit_button(below(5) ? &cv : NULL, clip, adv(), adv(), g, d, p);
        kit_keycap(below(5) ? &cv : NULL, clip, adv(), adv(), below(5) ? adv_markup(&m1) : NULL);
        KitHint hints[40];
        char labels[40][64];
        int count = below(3) ? range(0, 6) : range(0, 40);
        for (int i = 0; i < count; i++) {
            bclear(&m2);
            tok_markup(&m2, range(0, 2));
            snprintf(labels[i], sizeof labels[i], "%s", m2.p ? m2.p : "");
            hints[i] = (KitHint){(UiGlyph)range(0, UI_GLYPH_COUNT - 1), below(6) ? labels[i] : NULL};
        }
        KitHints o = {d, p, below(2) ? 0 : next32(), adv(), adv()};
        UiRect hits[40];
        kit_hint_bar(&cv, clip, adv_rect(), hints, count, below(4) ? &o : NULL, below(2) ? hits : NULL);
        kit_hint_bar(&cv, clip, adv_rect(), NULL, 0, NULL, NULL);
        kit_band(&cv, clip, adv_rect(), next32(), below(2));
        check_clip(allowed(clip), "buttons/hints");
    }
    CASE("kit_small_pieces", n) {
        UiRect clip = pick_clip();
        kit_label_value(&cv, clip, adv_rect(), adv_markup(&m1), adv_markup(&m2), adv(), adv());
        kit_divider(&cv, clip, adv(), adv(), adv(), next32());
        const char *labels[8];
        char texts[8][64];
        int count = range(0, 8);
        for (int i = 0; i < count; i++) {
            bclear(&m1);
            tok_markup(&m1, range(0, 2));
            snprintf(texts[i], sizeof texts[i], "%s", m1.p ? m1.p : "");
            labels[i] = below(8) ? texts[i] : NULL;
        }
        UiRect hits[8];
        kit_text_tabs(&cv, clip, adv_rect(), labels, count, adv(), below(2) ? hits : NULL);
        kit_text_tabs(&cv, clip, adv_rect(), NULL, 0, 0, NULL);
        kit_page_count(&cv, clip, adv_rect(), adv(), adv(), adv());
        check_clip(allowed(clip), "small pieces");
    }
    CASE("kit_status_dialogue_face", n) {
        UiRect clip = pick_clip();
        KitStatus s = {below(2) ? 0 : adv(), below(3) ? adv_markup(&m1) : NULL, below(2) ? -1 : (long)adv(), adv(), adv()};
        kit_status_strip(&cv, clip, adv_rect(), below(6) ? &s : NULL);
        KitDialogue d = kit_dialogue_default();
        if (below(2)) {
            d.face = below(2) ? range(0, 300) : adv(), d.face_right = below(2), d.face_flip = below(2);
            d.reveal = adv(), d.page = below(2) ? 0 : adv(), d.more = below(2), d.tick = next32();
            d.width = adv(), d.ink = below(2) ? range(0, 20) : adv();
            d.style = (KitFrameStyle)(below(3) ? range(0, 4) : adv()), d.frame = adv_frame();
        }
        UiRect face;
        (void)kit_dialogue_layout(adv_rect(), NULL, 0, below(4) ? &d : NULL, below(2) ? &face : NULL);
        kit_dialogue_markup(below(8) ? &cv : NULL, clip, adv_rect(), adv_markup(&m2), below(4) ? &d : NULL);
        kit_face_crop(below(8) ? &cv : NULL, clip, adv(), adv(), below(2) ? range(-1, 300) : adv(), adv(), adv(), adv(),
                      adv_paint());
        static KitMotion motion;
        kit_motion_frame(&motion, below(2) ? next64() : (unsigned long long)it_);
        kit_motion_set_reduced(&motion, below(4) == 0);
        kit_select_bar_slide(&cv, clip, below(6) ? &motion : NULL, below(2) ? range(0, 3) : adv(), adv_rect(), next32());
        (void)kit_motion_fade(&motion, adv(), below(2), adv());
        unsigned int light;
        (void)kit_button_colors(below(2) ? &light : NULL, NULL);
        check_clip(allowed(clip), "status strip / dialogue / face crop / select bar slide");
    }
    free(m1.p);
    free(m2.p);
}

static const unsigned char *substitute(void *user, unsigned int id, int *length)
{
    static unsigned char bytes[300];
    (void)user;
    for (int i = 0; i < 299; i++)
        bytes[i] = (unsigned char)(id * 7 + (unsigned int)i * 13);
    bytes[299] = 0;
    *length = id % 3 == 0 ? INT_MAX : (int)(id % 300);
    return id % 5 == 0 ? NULL : bytes;
}

static KitTextStyle adv_style(unsigned int *colors)
{
    KitTextStyle st = kit_text_style(below(2) ? range(0, 15) : adv(), below(2) ? range(0, 2) : adv());
    if (below(2)) {
        st.colors = below(3) ? NULL : colors;
        st.valign = below(2) ? range(0, 2) : adv();
        st.wrap = below(2);
        st.pitch = below(2) ? 0 : adv();
        st.max_lines = below(2) ? 0 : adv();
        st.reveal = below(2) ? -1 : adv();
        st.shadow = below(2);
        st.shadow_color = below(2) ? 0 : next32();
        st.page = below(2) ? 0 : adv();
        st.keep_colors = below(2);
        st.alpha = below(2) ? 0 : adv();
        st.tick = next32();
        st.item_icons[0] = adv(), st.item_icons[1] = adv();
        st.substitute = below(2) ? substitute : NULL;
        st.no_inline = below(2);
    }
    return st;
}

static void prim_text(int n)
{
    Buf m = {0};
    unsigned int colors[4] = {0, UI_RGBA(255, 0, 0, 255), UI_RGBA(0, 255, 0, 255), UI_RGBA(0, 0, 255, 255)};
    /* every byte as the last of an exact-size buffer: a tag or a two-byte
     * character cut short must not be read past the end */
    begin("kit_text last byte", 0);
    for (int size = 1; size <= 4; size++)
        for (int last = 0; last < 256; last++) {
            unsigned char *b = malloc((size_t)size);
            for (int i = 0; i < size - 1; i++)
                b[i] = (unsigned char)(0xc0 | (i * 7 + last) % 32);
            b[size - 1] = (unsigned char)last;
            KitTextStyle st = kit_text_style(0, KIT_LEFT);
            (void)kit_text_measure(b, size, 0, &st);
            st.wrap = 1;
            kit_text_draw(&cv, CLIP, CLIP, b, size, &st);
            free(b);
        }
    check_clip(allowed(CLIP), "kit_text last byte");
    CASE("kit_text_draw", n) {
        UiRect clip = pick_clip();
        KitTextStyle st = adv_style(colors);
        int len = below(3) ? range(0, 64) : range(64, 3000);
        unsigned char *bytes = malloc((size_t)len + 1);
        for (int i = 0; i < len; i++) {
            int k = below(10);
            bytes[i] = k < 6 ? (unsigned char)range(1, 0xbf) : k < 9 ? (unsigned char)(0xc0 | range(0, 31))
                                                                     : (unsigned char)next32();
        }
        bytes[len] = 0;
        input = (const char *)bytes, input_len = (size_t)len;
        int pass = below(4) == 0 ? (below(2) ? INT_MIN : -1) : len; /* never past the buffer */
        double t0 = now_ms();
        KitTextInfo info = kit_text_draw(&cv, clip, adv_rect(), below(10) ? bytes : NULL, pass, below(5) ? &st : NULL);
        CHECK(info.lines >= 0 && info.units >= 0, "text info");
        info = kit_text_measure(bytes, len, adv(), below(5) ? &st : NULL);
        CHECK(now_ms() - t0 < slow_ms, "kit_text slow");
        free(bytes);
        input = NULL;
        check_clip(allowed(clip), "kit_text_draw");
    }
    CASE("kit_text_markup", n) {
        UiRect clip = pick_clip();
        KitTextStyle st = adv_style(colors);
        bclear(&m);
        tok_markup(&m, range(0, 12));
        input = m.p, input_len = m.n;
        kit_text_markup(&cv, clip, adv_rect(), m.p, below(5) ? &st : NULL);
        kit_text_message(&cv, clip, adv_rect(), message_id(), below(5) ? &st : NULL);
        kit_text_format(&cv, clip, adv_rect(), below(5) ? &st : NULL, "%s %d %s", m.p ? m.p : "", adv(), "{A}");
        int cap = below(2) ? range(0, 8) : range(0, 3000);
        unsigned char *out = malloc(cap > 0 ? (size_t)cap : 1);
        int r = kit_text_encode(m.p ? m.p : "", out, cap);
        CHECK(r <= cap, "encode stays inside capacity (%d of %d)", r, cap);
        free(out);
        CHECK(kit_text_encode(NULL, NULL, 0) == -1, "encode NULL");
        input = NULL;
        check_clip(allowed(clip), "kit_text_markup");
    }
    CASE("kit_inline_graphic", n) {
        UiRect clip = pick_clip();
        int icons[2] = {adv(), adv()};
        unsigned int id = below(2) ? (unsigned int)range(0, 0x30) : next32();
        int w = kit_inline_graphic(below(5) ? &cv : NULL, clip, adv(), adv(), id, next32(), below(2) ? icons : NULL);
        CHECK(w >= 0, "inline graphic width");
        UiImage img;
        if (kit_glyph_image(below(2) ? (unsigned int)range(0, 0xc4) : next32(), adv(), below(8) ? &img : NULL) == 0)
            CHECK(img.w == 16 && img.h == 16 && img.px, "glyph image");
        check_clip(allowed(clip), "kit_inline_graphic");
    }
    CASE("kit_text_glyphs", n / 2) {
        UiRect clip = pick_clip();
        unsigned char bytes[16];
        int xoff[16], inks[16], count = below(4) ? range(0, 16) : adv();
        for (int i = 0; i < 16; i++)
            bytes[i] = (unsigned char)next32(), xoff[i] = adv(), inks[i] = below(2) ? range(0, 20) : adv();
        int placed = kit_text_glyphs(below(6) ? &cv : NULL, clip, adv(), adv(), below(8) ? bytes : NULL, below(3) ? xoff : NULL,
                                     below(3) ? inks : NULL, count > 16 ? 16 : count, adv());
        CHECK(placed >= 0 && placed <= (count > 0 ? count : 0), "glyphs placed (%d of %d)", placed, count);
        check_clip(allowed(clip), "kit_text_glyphs");
    }
    free(m.p);
}

static void fill_view(Canvas *c, UiRect clip, int x, int y, void *user)
{
    (void)user;
    kit_fill(c, clip, (UiRect){x - 1000, y - 1000, 3000, 3000}, UI_RGBA(30, 60, 90, 255));
    kit_line(c, clip, x - 5000, y, x + 5000, y + 50, UI_RGBA(255, 255, 255, 255));
}

static void prim_screen(int n)
{
    CASE("kit_screen", n) {
        UiRect clip = pick_clip(), area = adv_rect();
        (void)kit_safe(adv());
        (void)kit_place(adv(), adv(), adv_rect(), adv(), adv(), adv());
        (void)kit_fit(adv(), adv(), adv_rect(), (KitFit)(below(3) ? range(0, 4) : adv()), adv());
        (void)kit_ds_screen(adv(), adv(), adv());
        UiRect a, b;
        kit_ds_pair(adv(), below(2) ? &a : NULL, below(2) ? &b : NULL);
        UiRect parts[70];
        int count = below(3) ? range(-2, 5) : range(0, 70);
        kit_columns(adv_rect(), count, adv(), below(10) ? parts : NULL);
        kit_rows(adv_rect(), count, adv(), below(10) ? parts : NULL);
        kit_split(adv_rect(), adv(), below(2), below(2), adv(), below(2) ? &a : NULL, below(2) ? &b : NULL);
        (void)kit_slide_in(adv(), adv(), adv(), below(2), adv_rect(), adv(), adv());
        (void)kit_slide_out(adv(), adv(), adv(), below(2), adv_rect(), adv());
        UiRect dst;
        int k = kit_output_scale(adv(), adv(), below(2) ? &dst : NULL);
        CHECK(k >= 1, "output scale at least 1 (%d)", k);
        double t0 = now_ms();
        kit_backdrop(&cv, clip, area, pick_image(), (KitBackdrop)(below(4) ? range(0, 6) : adv()), adv(), adv_paint());
        CHECK(now_ms() - t0 < slow_ms, "kit_backdrop slow");
        check_clip(allowed(clip), "kit_backdrop");
    }
    CASE("kit_extend_soft", n / 5) {
        UiRect clip = pick_clip();
        double t0 = now_ms();
        kit_extend_soft(below(10) ? &cv : NULL, clip, adv_rect(), below(3) ? range(0, 1) : adv());
        CHECK(now_ms() - t0 < slow_ms, "kit_extend_soft slow");
        check_clip(allowed(clip), "kit_extend_soft");
    }
    begin("kit_output_scale", 0);
    static const int sizes[][2] = {{1280, 720}, {1920, 1080}, {2560, 1440}, {3840, 2160}};
    for (int i = 0; i < 4; i++) {
        UiRect dst;
        int k = kit_output_scale(sizes[i][0], sizes[i][1], &dst);
        CHECK(k == i + 2 + (i == 3) && dst.x == 0 && dst.y == 0, "exact scale for %dx%d", sizes[i][0], sizes[i][1]);
    }
}

static void prim_view(int n)
{
    KitLayout *lay = NULL;
    if (nlayouts)
        kit_layout_open(layouts[0].file, layouts[0].id, &lay);
    KitDisplay *d = malloc(sizeof *d);
    int have_display = d && kit_display_open(0, "us", d) == 0;
    CASE("kit_view", n) {
        UiRect clip = pick_clip(), area = adv_rect();
        KitFit fit = (KitFit)(below(4) ? range(0, 4) : adv());
        int anchor = below(2) ? range(0, 10) : adv();
        double t0 = now_ms();
        UiRect box = kit_view(&cv, clip, area, fit, anchor, below(2) ? range(-1, 700) : adv(),
                              below(2) ? range(-1, 400) : adv(), below(10) ? fill_view : NULL, NULL);
        CHECK(box.w >= 0 && box.h >= 0, "view box");
        check_clip(both(clip, allowed(area)), "kit_view");
        switch (below(3)) {
        case 0:
            if (have_display) {
                KitDisplayDraw o = kit_display_draw_default();
                o.variant = adv(), o.source_entry = below(2) ? -1 : adv();
                kit_view_display(&cv, clip, area, fit, anchor, below(6) ? d : NULL, adv(), below(3) ? &o : NULL);
            }
            break;
        case 1: kit_view_scene(&cv, clip, area, fit, anchor, below(2) ? range(-1, 30) : adv()); break;
        default: {
            KitLayoutDraw o = {adv(), adv(), adv(), next32(), below(2)};
            kit_view_layout(&cv, clip, area, fit, anchor, below(6) ? lay : NULL, below(3) ? &o : NULL);
            break;
        }
        }
        CHECK(now_ms() - t0 < slow_ms, "kit_view slow");
        check_clip(both(clip, allowed(area)), "kit_view_*");
    }
    CASE("kit_layout_rebox", n) {
        UiRect clip = pick_clip();
        int ids[8], count = below(4) ? range(0, 8) : adv();
        for (int i = 0; i < 8; i++)
            ids[i] = below(3) ? range(0, 40) : adv();
        int shown = kit_layout_rebox(below(8) ? lay : NULL, below(8) ? ids : NULL, count > 8 ? 8 : count, adv_rect());
        CHECK(shown >= 0 && shown <= 8, "rebox shows at most its ids (%d)", shown);
        double t0 = now_ms();
        kit_layout_draw(&cv, clip, adv(), adv(), lay, NULL);
        CHECK(now_ms() - t0 < slow_ms, "reboxed layout slow");
        check_clip(allowed(clip), "kit_layout_rebox + draw");
        if (lay && below(4) == 0)
            kit_layout_reset(lay);
    }
    kit_layout_free(lay);
    free(d);
}

static void prim_anim(int n)
{
    CASE("kit_anim", n) {
        unsigned int t = next32();
        int i = adv();
        int dx, dy, op;
        (void)kit_sin(t), (void)kit_cos(t), (void)kit_wave(i, t), (void)kit_pulse_opacity(t);
        KitTransition tr = {adv(), adv(), adv(), adv()};
        kit_transition(tr, adv(), below(2), &dx, &dy, &op);
        kit_transition(KIT_TRANSITION_NUMBER, adv(), below(2), &dx, &dy, &op);
        int x, y;
        kit_sequence_tween(adv(), adv(), adv(), adv(), adv(), &x, &y, &op);
        (void)kit_window_scale(adv(), below(2));
        (void)kit_message_slide(adv(), adv(), below(2));
        (void)kit_list_slide(adv(), adv(), adv(), below(2));
        (void)kit_more_marker(t), (void)kit_cursor_bob(t), (void)kit_grid_cursor_bob(t);
        (void)kit_blink(t, adv()), (void)kit_unit_frame(t), (void)kit_inline_step(t);
        (void)kit_fade_level(adv(), adv(), adv(), adv());
        (void)kit_pulse_strength(t, below(2));
        (void)kit_count_step(below(2) ? adv() : LONG_MIN, below(2) ? adv() : LONG_MAX, adv());
        (void)kit_key_repeat(adv());
        (void)kit_reveal(adv(), adv());
        (void)kit_sound(adv());
        (void)kit_sound_list_action(adv());
    }
    /* in range, the overflow-safe forms equal the int code they replaced:
     * kit_fade_level stepped tick by tick, kit_count_step's one formula */
    begin("kit_anim reference", 0);
    for (int from = -18; from <= 18; from += 3)
        for (int to = -18; to <= 18; to += 4)
            for (int frames = -1; frames <= 40; frames += 3)
                for (int tick = -2; tick <= 60; tick += 2) {
                    int current = from * 0x1000, target = to * 0x1000, f = frames < 0 ? 0 : frames;
                    int step = (target - current) / (f + 1);
                    for (int i = 0; i < tick; i++) {
                        current += step;
                        if ((step >= 0 && current > target) || (step < 0 && current < target) || step == 0)
                            current = target;
                    }
                    int level = current / 0x1000;
                    level = level < -16 ? -16 : level > 16 ? 16 : level;
                    CHECK(kit_fade_level(from, to, frames, tick) == level, "kit_fade_level(%d, %d, %d, %d)", from, to,
                          frames, tick);
                }
    for (long from = -45; from <= 45; from += 7)
        for (long to = -45; to <= 45; to += 6)
            for (int tick = -1; tick <= 22; tick++) {
                long delta = to - from, steps = labs(delta) < 20 ? labs(delta) : 20;
                long want = steps == 0 || tick >= steps ? to : tick <= 0 ? from : from + delta * tick / steps;
                CHECK(kit_count_step(from, to, tick) == want, "kit_count_step(%ld, %ld, %d)", from, to, tick);
            }
}

/* ---------------------------------------------------------- accessors */

static const int BAD[] = {INT_MIN, -100000, -2, -1};
static const char *const BAD_NAMES[] = {"", "nonexistent", "../../etc/passwd", "%s%n%s",
                                        ("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                                         "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa")};

/* Indices around COUNT and the extremes. */
static int idx(int count, int k)
{
    static const int off[] = {0, 1, 2};
    switch (k % 8) {
    case 0: return BAD[(k / 8) % 4];
    case 1: return count;
    case 2: return count + off[(k / 8) % 3];
    case 3: return INT_MAX;
    case 4: return count > 0 ? count - 1 : 0;
    case 5: return 0;
    case 6: return count / 2;
    default: return range(-3, count + 3);
    }
}

static int image_ok(const UiImage *img)
{
    if (!img->px)
        return img->w == 0 && img->h == 0;
    if (img->w <= 0 || img->h <= 0 || img->w > 4096 || img->h > 4096)
        return 0;
    /* touch the last pixel: ASan sees an image smaller than it claims */
    volatile unsigned int last = img->px[(size_t)img->w * img->h - 1];
    (void)last;
    return 1;
}

static void accessors_assets(int rounds)
{
    UiImage img;
    UiRect r;
    for (int k = 0; k < rounds; k++) {
        begin("assets", k);
        int tc = kit_texture_count(), nc = kit_texture_name_count();
        int t = idx(tc, k), bank = below(2) ? range(-1, 20) : adv(), lang = below(2) ? range(-1, 5) : adv();
        KitTextureInfo ti;
        int rc = kit_texture_info(t, &ti);
        CHECK(rc != 0 || (t >= 0 && t < tc), "texture_info(%d) of %d", t, tc);
        rc = kit_texture_image(t, bank, &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "texture_image(%d, %d)", t, bank);
        rc = kit_texture_rect(t, adv(), &r);
        (void)kit_texture_name(idx(nc, k));
        (void)kit_texture_name_localized(below(4) ? BAD_NAMES[below(5)] : NULL);
        (void)kit_texture_find(below(3) ? pick_texture() : BAD_NAMES[below(5)], lang);
        (void)kit_texture_at(adv(), adv());
        int l;
        (void)kit_texture_label(t, below(2) ? &l : NULL);
        rc = kit_texture_lang(below(3) ? pick_texture() : BAD_NAMES[below(5)], lang, bank, &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "texture_lang");
        (void)kit_lang_code(adv());
        unsigned int rgba;
        rc = kit_menu_color(idx(kit_menu_color_count(), k), &rgba);
        KitMemTexInfo mi;
        int mc = kit_memtex_path_count();
        const char *mp = kit_memtex_path(idx(mc, k));
        (void)kit_memtex_info(mp ? mp : BAD_NAMES[below(5)], &mi);
        rc = kit_memtex(mp ? mp : BAD_NAMES[below(5)], &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "memtex");
        rc = kit_node_gra(idx(kit_node_gra_count(), k), &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "node_gra");
        (void)kit_worldmap_patch_node(idx(kit_worldmap_patch_count(), k));
        KitMapPatch patch;
        rc = kit_worldmap_patch(adv(), &patch, &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "worldmap_patch");
        rc = kit_worldmap_area(idx(KIT_WORLDMAP_AREAS, k), next32(), &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "worldmap_area");
        (void)kit_worldmap_node_area(adv());
        unsigned int pal[16];
        int count;
        const char *pp = kit_palette_path(idx(kit_palette_path_count(), k));
        (void)kit_palette_file(pp ? pp : BAD_NAMES[below(5)], pal, below(2) ? 16 : range(-5, 16), &count);
        const char *cp = kit_cel_path(idx(kit_cel_path_count(), k));
        (void)kit_cel_count(cp ? cp : BAD_NAMES[below(5)]);
        KitCel cel;
        rc = kit_cel(cp ? cp : BAD_NAMES[below(5)], adv(), below(2) ? NULL : BAD_NAMES[below(5)], &cel, &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "cel");
        (void)kit_digit_texture(adv()), (void)kit_digit_base(adv());
        rc = kit_digit_image(idx(KIT_DIGITSET_COUNT, k), adv(), adv(), &img, &r);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "digit image");
        const char *tn;
        int rect, b;
        (void)kit_icon(idx(KIT_ICON_COUNT, k), &tn, &rect, &b);
        rc = kit_icon_image(idx(KIT_ICON_COUNT, k), &img, &r);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "icon image");
        (void)kit_shop_tab_rect(adv(), adv()), (void)kit_bank_tab_rect(adv(), adv());
        int flag;
        (void)kit_status_icon_row(idx(kit_status_icon_count(), k), &flag, &rect, &b);
        (void)kit_status_icon_for_flag(adv(), adv(), &b);
        rc = kit_status_icon_image(adv(), adv(), &img, &r);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "status icon image");
        (void)kit_face_count(), (void)kit_unit_image_count(idx(kit_unit_entry_count(), k)), (void)kit_item_icon_count();
        (void)kit_static((unsigned int)adv(), (unsigned int)adv());
        (void)kit_static_string((unsigned int)adv());
        (void)kit_color(adv()), (void)kit_color555(adv()), (void)kit_as_tint(next32());
        /* art.h, as the kit reaches it */
        (void)art_ui_texture_rect(pick_texture(), adv(), &r);
        rc = art_ui_texture_palette(pick_texture(), adv(), &img);
        CHECK(rc == 0 ? image_ok(&img) : 1, "art palette image");
        rc = art_face(adv(), &img);
        rc = art_item_icon(adv(), &img);
        rc = art_unit_image(adv(), adv(), &img);
    }
}

static void accessors_nc(int rounds)
{
    UiImage img;
    for (int k = 0; k < rounds; k++) {
        begin("nc", k);
        int e = idx(KIT_NC_ENTRIES, k), list = adv();
        (void)kit_nc_set_language(below(2) ? range(-1, 4) : adv());
        (void)kit_nc_kind(e);
        KitNcLayout lay;
        (void)kit_nc_entry_layout(e, &lay);
        const unsigned int *colors;
        const unsigned short *bgr;
        int count;
        if (kit_nc_palette(e, &colors, &bgr, &count) == 0 && count > 0) {
            volatile unsigned int last = colors[count - 1];
            (void)last;
        }
        const unsigned char *data;
        unsigned int size;
        (void)kit_nc_character(e, &data, &size);
        const unsigned short *map;
        (void)kit_nc_tilemap(e, &map, &count);
        (void)kit_nc_sprite_lists(e);
        (void)kit_nc_sprite_parts(e, list);
        KitNcSpritePart part;
        (void)kit_nc_sprite_part(e, list, adv(), &part);
        (void)kit_nc_sprite_texels(e, &data, &size);
        int bpp, pe, ox, oy;
        (void)kit_nc_sprite_format(e, &bpp, &pe);
        int rc = kit_nc_sprite(e, below(2) ? range(-1, 40) : list, below(2) ? -1 : adv(), &img, &ox, &oy);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "nc sprite %d", e);
        rc = kit_nc_sprite_ex(e, list, adv(), adv(), &img, &ox, &oy);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "nc sprite ex");
        rc = kit_nc_background(adv(), adv(), adv(), &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "nc background");
        rc = kit_nc_background_ex(idx(KIT_NC_ENTRIES, k + 1), idx(KIT_NC_ENTRIES, k + 2), idx(KIT_NC_ENTRIES, k + 3),
                                  adv(), adv(), &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "nc background ex");
        int sc = kit_nc_scene_count(), s = idx(sc, k);
        const char *name;
        rc = kit_nc_scene(s, &img, below(2) ? &name : NULL);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "nc scene");
        (void)kit_nc_scene_layers(s);
        KitNcLayer layer;
        (void)kit_nc_scene_layer(s, adv(), &layer);
        UiRect clip = pick_clip();
        int bad = s < 0 || s >= sc;
        rc = kit_nc_scene_draw(&cv, clip, s, adv(), adv());
        if (bad)
            CHECK(rc != 0 && untouched(), "a bad nc scene draws nothing");
        check_clip(allowed(clip), "kit_nc_scene_draw");
        int value;
        (void)kit_nc_subres_count(adv());
        (void)kit_nc_subres_value(adv(), adv(), &value);
        int tick;
        (void)kit_curve_keys(adv(), adv());
        (void)kit_curve_key(adv(), adv(), adv(), &tick, &value);
        (void)kit_curve_eval(idx(KIT_CURVE_ENTRIES, k), range(-1, 3), adv());
        rc = kit_nc_job_label(adv(), &img);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "job label");
    }
    kit_nc_set_language(KIT_NC_US);
}

static void accessors_display(int rounds)
{
    KitDisplay *d = malloc(sizeof *d);
    KitDisplayState *states = malloc(KIT_DISPLAY_MAX_NODES * sizeof *states);
    for (int k = 0; k < rounds; k++) {
        begin("display", k);
        int n = kit_display_count(), i = idx(n, k);
        (void)kit_display_info(i);
        (void)kit_display_index(below(2) ? pick_display() : BAD_NAMES[below(5)]);
        static const char *const langs[] = {"us", "de", "es", "fr", "xx", "", "../.."};
        const char *lang = below(3) ? langs[below(4)] : langs[4 + below(3)];
        int rc = kit_display_open(i, lang, d);
        if (rc != 0 && below(2))
            rc = kit_display_open_name(below(2) ? pick_display() : BAD_NAMES[below(5)], lang, d);
        UiRect clip = pick_clip();
        if (rc == 0) {
            KitDisplayDraw o = kit_display_draw_default();
            o.variant = below(2) ? range(0, 4) : adv(), o.source_entry = below(2) ? -1 : adv();
            float loop[2] = {(float)adv(), (float)adv()};
            o.loop = below(4) ? NULL : loop;
            (void)kit_display_number(d, adv());
            (void)kit_display_set_number(d, adv(), adv());
            (void)kit_display_set_number_at(d, adv(), adv(), adv());
            (void)kit_display_find(d, adv());
            double t0 = now_ms();
            kit_display_draw(&cv, clip, adv(), adv(), d, below(2) ? range(0, 300) : adv(), below(5) ? &o : NULL);
            CHECK(now_ms() - t0 < slow_ms, "kit_display_draw slow");
            int m = kit_display_eval(d, below(2) ? (float)range(0, 10) : (float)adv(), adv(), states,
                                     below(4) ? KIT_DISPLAY_MAX_NODES : range(-1, 3));
            unsigned short pal[256];
            if (m > 0)
                (void)kit_display_palette(d, &states[below(m < KIT_DISPLAY_MAX_NODES ? m : 1)], pal, range(-1, 256));
            if (d->obn) {
                (void)kit_obn_entry(d->obn, (unsigned int)adv());
                const KitObnEntry *en = kit_obn_entry(d->obn, (unsigned int)below(d->obn->count + 2));
                if (en)
                    CHECK(image_ok(&en->image), "obn entry image");
            }
            if (d->ebn)
                (void)kit_ebn_keyframe(d->ebn, adv(), adv(), adv());
        }
        check_clip(allowed(clip), "kit_display_draw");
        (void)kit_display_clock(below(2) ? (float)adv() : -1.0f, adv(), NULL);
        (void)kit_display_ticks((float)adv());
        (void)kit_display_number_offset(adv());
        int index, src;
        (void)kit_display_indicator(adv(), &index, &src);
        const KitObn *obn;
        const KitEbn *ebn;
        (void)kit_obn_open(below(2) ? BAD_NAMES[below(5)] : "battle/st_num/us/bt_num.obn", &obn);
        (void)kit_ebn_open(BAD_NAMES[below(5)], NULL, &ebn);
        /* a zeroed instance: a caller that did not open one */
        memset(d, 0, sizeof *d);
        d->info = -1;
        kit_display_draw(&cv, clip, adv(), adv(), d, adv(), NULL);
        CHECK(kit_display_eval(d, 0.0f, 0, states, KIT_DISPLAY_MAX_NODES) <= 0, "eval of an empty instance");
        (void)kit_display_number(d, adv());
        check_clip(allowed(clip), "empty display");
        kit_display_draw(&cv, clip, 0, 0, NULL, 0, NULL);
        CHECK(untouched(), "NULL display draws nothing");
    }
    free(states);
    free(d);
}

static void accessors_sprite(int rounds)
{
    UiImage img;
    for (int k = 0; k < rounds; k++) {
        begin("sprite", k);
        int sets = kit_sprite_set_count(), set = idx(sets, k), anim = below(2) ? range(-1, 130) : adv();
        int bank = below(2) ? range(-1, 2) : adv(), layer = below(2) ? range(-1, 4) : adv();
        (void)kit_sprite_format(set), (void)kit_sprite_palette_bytes(set), (void)kit_sprite_palette_colors(set);
        (void)kit_sprite_palette_count(set);
        unsigned int pal[300];
        (void)kit_sprite_palette(set, adv(), pal, below(2) ? 256 : range(-1, 300));
        (void)kit_sprite_frame_count(set);
        UiRect pieces[64];
        (void)kit_sprite_frame_pieces(set, adv(), pieces, below(2) ? 64 : range(-1, 64));
        int ax, ay;
        int rc = kit_sprite_frame_image(set, below(2) ? range(-1, 40) : adv(), adv(), &img, &ax, &ay);
        CHECK(rc == 0 ? image_ok(&img) : img.px == NULL, "frame image");
        (void)kit_sprite_animation_slots();
        (void)kit_sprite_layer_mask(set, anim), (void)kit_sprite_animation_count(set);
        (void)kit_sprite_animation_id(set, adv());
        KitSpriteLayer sl;
        (void)kit_sprite_layer(set, anim, bank, layer, &sl);
        KitSpriteCommand cmd;
        (void)kit_sprite_command(set, anim, bank, layer, adv(), &cmd);
        KitSpriteStep step;
        (void)kit_sprite_step(set, anim, bank, layer, next32(), below(2), &step);
        (void)kit_sprite_length(set, anim, bank);
        UiRect clip = pick_clip(), box;
        int bad = set < 0 || set >= sets;
        double t0 = now_ms();
        rc = kit_sprite_draw(&cv, clip, adv(), adv(), set, anim, next32(), adv(), below(2) ? range(0, 31) : adv(),
                             adv_paint());
        CHECK(now_ms() - t0 < slow_ms, "kit_sprite_draw slow");
        if (bad)
            CHECK(rc != 0 && untouched(), "a bad set draws nothing");
        check_clip(allowed(clip), "kit_sprite_draw");
        (void)kit_sprite_bounds(set, anim, next32(), adv(), &box);
        int s2, p2;
        (void)kit_sprite_unit(adv(), adv(), below(2), &s2, &p2);
    }
}

static int cell_fill(void *user, KitLayout *cell, int item)
{
    (void)user;
    for (int i = 0; i < kit_layout_count(cell); i++) {
        KitElement *e = kit_layout_at(cell, i);
        if (e && e->e.kind == DSL_TEXT)
            kit_layout_format(cell, e->e.id, "Item %d {A}", item);
    }
    return item % 7 != 3;
}

/* kit_layout_cell_at finds the cell directly: it must answer as a scan of
 * every item's kit_layout_cell_rect does, scrolled or not. */
static void layout_cell_reference(void)
{
    int lists = 0;
    for (int f = 0; f < nlayouts; f++) {
        KitLayout *l = NULL;
        if (kit_layout_open(layouts[f].file, layouts[f].id, &l) != 0)
            continue;
        for (int id = 0; id < 0x40; id++) {
            KitElement *k = kit_layout_find(l, id);
            if (!k || k->e.kind != DSL_LIST)
                continue;
            lists++;
            if (lists == 1) {
                /* lists nested in list cells, as a corrupted file could chain them without end:
                 * eight copies of this layout, each list's cells the next copy. Drawing stops
                 * after four levels, so the deeper copies' cells are never asked for. */
                begin("nested lists", 0);
                static Canvas nested;
                enum { DEEP = 8 };
                KitLayout *chain[DEEP] = {0}, *own[DEEP] = {0};
                int opened = 1;
                for (int d = 0; d < DEEP; d++)
                    opened = opened && kit_layout_open(layouts[f].file, layouts[f].id, &chain[d]) == 0;
                for (int d = 0; opened && d < DEEP; d++) {
                    KitElement *e = kit_layout_find(chain[d], id);
                    nested_id = id, nested_calls[d] = 0;
                    if (d == 0)
                        kit_layout_list(chain[d], id, 2, nested_cell, (void *)0);
                    own[d] = e->cells;
                    if (d + 1 < DEEP)
                        e->cells = chain[d + 1];
                }
                if (opened)
                    kit_layout_draw_at(&nested, KIT_ALL, 0, 0, chain[0], NULL);
                CHECK(!opened || (nested_calls[0] > 0 && nested_calls[3] > 0 && nested_calls[4] == 0 && nested_calls[7] == 0), "nested lists stop at four levels (%d %d %d)",
                      nested_calls[0], nested_calls[3], nested_calls[4]);
                for (int d = 0; d < DEEP; d++) {
                    if (opened)
                        kit_layout_find(chain[d], id)->cells = own[d];
                    kit_layout_free(chain[d]);
                }
            }
            begin("kit_layout_cell_at reference", lists);
            int items = range(0, 40);
            kit_layout_list(l, id, items, NULL, NULL);
            k->scroll_row = range(-2, 4), k->scroll_col = range(-1, 2);
            int ox = range(-50, 300), oy = range(-50, 200);
            for (int p = 0; p < 300; p++) {
                int x = range(-60, 700), y = range(-60, 420), want = -1;
                for (int item = 0; item < items && want < 0; item++) {
                    UiRect r = kit_layout_cell_rect(l, id, item, ox, oy);
                    if (r.w > 0 && x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h)
                        want = item;
                }
                CHECK(kit_layout_cell_at(l, id, ox, oy, x, y) == want, "cell_at %d,%d in list %d of %s %d", x, y, id,
                      layouts[f].file, layouts[f].id);
            }
        }
        kit_layout_free(l);
    }
    printf("  %d lists checked against a scan\n", lists);
}

static void accessors_layout(int rounds)
{
    for (int k = 0; k < rounds; k++) {
        begin("layout", k);
        KitLayout *l = NULL;
        LayoutRef r = layouts[below(nlayouts)];
        int rc = below(6) ? kit_layout_open(r.file, r.id, &l)
                          : kit_layout_open(below(4) ? BAD_NAMES[below(5)] : NULL, adv(), &l);
        CHECK(rc == 0 ? l != NULL : l == NULL, "open result");
        int n = kit_layout_count(l);
        (void)kit_layout_dsl(l), (void)kit_layout_info(l);
        (void)kit_layout_at(l, idx(n, k));
        for (int j = 0; j < 12; j++) {
            int id = below(3) ? range(-1, 0x60) : adv();
            switch (below(16)) {
            case 0: kit_layout_show(l, id, adv()); break;
            case 1: kit_layout_show_one(l, id, adv()); break;
            case 2: kit_layout_opacity(l, id, adv()); break;
            case 3: kit_layout_dim(l, id, adv()); break;
            case 4: {
                unsigned char bytes[400];
                for (int i = 0; i < 400; i++)
                    bytes[i] = (unsigned char)next32();
                kit_layout_text(l, id, below(5) ? bytes : NULL, below(2) ? range(-1, 400) : range(-1, 400));
                break;
            }
            case 5: kit_layout_message(l, id, message_id()); break;
            case 6: {
                Buf m = {0};
                tok_markup(&m, range(0, 10));
                kit_layout_markup(l, id, below(8) ? m.p : NULL);
                free(m.p);
                break;
            }
            case 7: kit_layout_number(l, id, below(2) ? adv() : LONG_MAX, adv()); break;
            case 8: kit_layout_rect(l, id, adv()); break;
            case 9: kit_layout_palette(l, id, adv()); break;
            case 10: kit_layout_percent(l, id, adv()); break;
            case 11: kit_layout_move(l, id, adv(), adv()); break;
            case 12: kit_layout_resize(l, id, adv(), adv()); break;
            case 13: kit_layout_list(l, id, below(2) ? INT_MAX : adv(), below(4) ? cell_fill : NULL, NULL); break;
            case 14: kit_layout_select(l, id, below(2) ? INT_MAX : adv()); break;
            default: kit_layout_reset(below(4) ? l : NULL); break;
            }
        }
        UiRect clip = pick_clip();
        KitLayoutDraw o = {adv(), adv(), adv(), next32(), below(2)};
        double t0 = now_ms();
        rc = below(2) ? kit_layout_draw(&cv, clip, adv(), adv(), l, below(3) ? &o : NULL)
                      : kit_layout_draw_at(&cv, clip, adv(), adv(), l, below(3) ? &o : NULL);
        CHECK(l ? rc >= 0 : rc == -1, "layout draw result %d", rc);
        int id = below(3) ? range(-1, 0x60) : adv();
        (void)kit_layout_element_rect(l, id, adv(), adv());
        (void)kit_layout_list_rect(l, id, adv(), adv());
        (void)kit_layout_cell_rect(l, id, adv(), adv(), adv());
        (void)kit_layout_cell_at(l, id, adv(), adv(), adv(), adv());
        CHECK(now_ms() - t0 < slow_ms, "layout slow");
        check_clip(allowed(clip), "kit_layout_draw");
        (void)kit_layout_file(adv()), (void)kit_layout_ids(BAD_NAMES[below(5)]);
        (void)kit_layout_id(BAD_NAMES[below(5)], adv());
        kit_layout_free(l);
    }
    begin("layout-null", 0);
    CHECK(kit_layout_open("Data", 0, NULL) != 0, "open into NULL");
    CHECK(kit_layout_draw(&cv, CLIP, 0, 0, NULL, NULL) == -1 && untouched(), "draw NULL");
    kit_layout_free(NULL);
}

/* ----------------------------------------------------- mutated files */

static unsigned char *mutated(const unsigned char *src, unsigned int n, unsigned int *out_n)
{
    unsigned int m = n;
    if (below(4) == 0)
        m = n ? (unsigned int)below((int)n) : 0;
    unsigned char *p = malloc(m ? m : 1);
    if (m)
        memcpy(p, src, m);
    int flips = below(3) == 0 ? range(20, 200) : range(1, 8);
    for (int i = 0; m && i < flips; i++) {
        unsigned int at = below(3) == 0 && m > 64 ? (unsigned int)below(64) : (unsigned int)below((int)m);
        switch (below(4)) {
        case 0: p[at] = 0xff; break;
        case 1: p[at] = 0; break;
        case 2: p[at] ^= (unsigned char)(1u << below(8)); break;
        default: p[at] = (unsigned char)next32(); break;
        }
    }
    *out_n = m;
    return p;
}

static void parsers(int rounds)
{
    /* obn and ebn pairs from the display table */
    int nd = kit_display_count();
    KitDisplay *d = malloc(sizeof *d);
    KitDisplayState *states = malloc(KIT_DISPLAY_MAX_NODES * sizeof *states);
    for (int k = 0; k < rounds; k++) {
        begin("parse-obn-ebn", k);
        const KitDisplayInfo *info = kit_display_info(k % (nd > 0 ? nd : 1));
        if (!info)
            break;
        char obn_path[256], ebn_path[256];
        snprintf(obn_path, sizeof obn_path, info->obn_format, "us");
        snprintf(ebn_path, sizeof ebn_path, info->ebn_format, "us");
        unsigned int on = 0, en = 0;
        unsigned char *ob = romfs_read(obn_path, &on), *eb = romfs_read(ebn_path, &en);
        if (!ob || !eb) {
            free(ob), free(eb);
            continue;
        }
        unsigned int mn;
        unsigned char *mo = below(2) ? mutated(ob, on, &mn) : (mn = on, memcpy(malloc(on ? on : 1), ob, on));
        KitObn obn;
        int obn_ok = kit_obn_parse(mo, mn, &obn) == 0;
        free(mo); /* documented as copied */
        if (obn_ok)
            for (int i = 0; i < obn.count + 2; i++) {
                const KitObnEntry *e = kit_obn_entry(&obn, (unsigned int)i);
                if (e)
                    CHECK(image_ok(&e->image), "mutated obn entry %d image", i);
            }
        unsigned char *me = mutated(eb, en, &mn);
        KitEbn ebn;
        int ebn_ok = kit_ebn_parse(me, mn, obn_ok ? &obn : NULL, &ebn) == 0;
        free(me);
        if (ebn_ok && obn_ok && kit_display_make(&ebn, &obn, d) == 0) {
            UiRect clip = pick_clip();
            for (int t = 0; t < 4; t++) {
                double t0 = now_ms();
                kit_display_draw(&cv, clip, range(-100, 700), range(-100, 400), d, below(2) ? range(0, 200) : adv(),
                                 NULL);
                CHECK(now_ms() - t0 < slow_ms, "mutated display draw slow");
                int m = kit_display_eval(d, (float)range(0, 5), range(0, 4), states, KIT_DISPLAY_MAX_NODES);
                unsigned short pal[256];
                for (int s = 0; s < m && s < KIT_DISPLAY_MAX_NODES; s++)
                    (void)kit_display_palette(d, &states[s], pal, 256);
            }
            check_clip(allowed(clip), "mutated display");
        }
        if (ebn_ok)
            kit_ebn_free(&ebn);
        if (obn_ok)
            kit_obn_free(&obn);
        free(ob), free(eb);
    }
    free(states);
    free(d);
    /* nc entries */
    for (int k = 0; k < rounds; k++) {
        begin("parse-nc", k);
        int entry = k % KIT_NC_ENTRIES;
        unsigned int n = 0;
        unsigned char *raw = romfs_pak_entry("menu/nc_rom/us/nc_rom.idx", "menu/nc_rom/us/nc.pak", entry, &n);
        if (!raw)
            continue;
        unsigned int mn;
        unsigned char *m = mutated(raw, n, &mn);
        KitNcLayout lay;
        int kind = below(4) ? kit_nc_kind(entry) : range(-1, 6);
        if (kit_nc_layout(m, mn, kind, &lay) == 0)
            CHECK((unsigned long long)lay.data_offset + lay.data_size <= mn, "nc layout inside the data");
        free(m), free(raw);
    }
    /* sprite sets */
    int sets = kit_sprite_set_count(), slots = kit_sprite_animation_slots();
    for (int k = 0; k < rounds / 2 && sets > 0 && slots > 0; k++) {
        begin("parse-sprite", k);
        int set = (k * 37) % sets;
        unsigned int sn = 0, cn = 0;
        unsigned char *sst = romfs_pak_entry("char/rom/rom_idx/UnitSst.rom_idx", "char/rom/pak/UnitSst.pak", set, &sn);
        unsigned char *cg = romfs_pak_entry("char/rom/rom_idx/UnitCg.rom_idx", "char/rom/pak/UnitCg.pak", set, &cn);
        unsigned char *masks = malloc((size_t)slots);
        for (int a = 0; a < slots; a++)
            masks[a] = (unsigned char)(below(4) ? kit_sprite_layer_mask(set, a) : (int)next32());
        if (sst && cg) {
            unsigned int msn, mcn;
            unsigned char *ms = below(3) ? mutated(sst, sn, &msn) : (msn = sn, memcpy(malloc(sn ? sn : 1), sst, sn));
            unsigned char *mc = below(3) ? mutated(cg, cn, &mcn) : (mcn = cn, memcpy(malloc(cn ? cn : 1), cg, cn));
            int frames, layers;
            double t0 = now_ms();
            (void)kit_sprite_parse(ms, msn, mc, mcn, masks, slots, &frames, &layers);
            CHECK(now_ms() - t0 < slow_ms, "sprite parse slow");
            free(ms), free(mc);
        }
        free(masks), free(sst), free(cg);
    }
    /* dsl files */
    for (int k = 0; k < rounds; k++) {
        begin("parse-dsl", k);
        char path[128];
        snprintf(path, sizeof path, "menu/dsl_bin/us/%s_dsl.bin", kit_layout_file(k % kit_layout_file_count()));
        unsigned int n = 0;
        unsigned char *raw = romfs_read(path, &n);
        if (!raw)
            continue;
        unsigned int mn;
        unsigned char *m = mutated(raw, n, &mn);
        Dsl *dsl = NULL;
        if (dsl_parse(m, mn, &dsl) == 0) {
            UiRect clip = pick_clip();
            for (int id = 0; id < 64; id++) {
                const DslLayout *lay = dsl_layout(dsl, id);
                for (int i = 0; lay && i < lay->count && i < 200; i++)
                    if (lay->elements[i].kind == DSL_IMAGE)
                        dsl_draw_image(&cv, clip, range(-50, 600), range(-50, 300), dsl, &lay->elements[i]);
            }
            check_clip(allowed(clip), "mutated dsl");
            dsl_free(dsl);
        }
        free(m), free(raw);
    }
}

/* ---------------------------------------------------- languages, cycles */

static void languages(int cycles)
{
    size_t before = 0;
    for (int c = 0; c < cycles; c++) {
        begin("language-cycle", c);
        if (c == 2)
            before = __sanitizer_get_current_allocated_bytes();
        for (int lang = -1; lang <= KIT_LANGUAGES; lang++) {
            int rc = kit_set_language(lang);
            CHECK((rc == 0) == (lang >= 0 && lang < KIT_LANGUAGES), "set_language(%d) = %d", lang, rc);
            KitLayout *l = NULL;
            /* the same files every cycle: the art and DSL caches fill in the
             * first cycles, so growth after them is a leak */
            LayoutRef r = layouts[(lang + 1) % nlayouts];
            if (kit_layout_open(r.file, r.id, &l) == 0) {
                for (int id = 0; id < 0x40; id++) {
                    kit_layout_message(l, id, 24107);
                    kit_layout_list(l, id, 30, cell_fill, NULL);
                    kit_layout_select(l, id, 12);
                }
                /* switch mid-stream: open in one language, draw in another */
                kit_set_language((lang + 2) & 3);
                kit_layout_draw(&cv, CLIP, 200, 120, l, NULL);
                KitTextStyle st = kit_text_style(0, KIT_LEFT);
                kit_text_message(&cv, CLIP, (UiRect){200, 120, 240, 120}, 24107, &st);
                kit_set_language(lang & 3);
                kit_layout_draw(&cv, CLIP, 210, 130, l, NULL);
                kit_layout_free(l);
            }
            UiImage img;
            kit_texture_lang("win_sys_1", lang, 1, &img);
            kit_sprite(&cv, CLIP, 220, 140, "win_title", 3, 0, kit_paint());
            KitDisplay *d = malloc(sizeof *d);
            static const char *const codes[] = {"us", "de", "es", "fr"};
            if (d && kit_display_open(0, codes[lang & 3], d) == 0)
                kit_display_draw(&cv, CLIP, 320, 180, d, c, NULL);
            free(d);
            kit_nc_set_language(lang);
            kit_nc_scene_draw(&cv, CLIP, 0, 200, 120);
            kit_scene_draw(&cv, CLIP, "text 200 120 200 16 \"{msg:24107}\"\nlayout Data 0 200 120", (unsigned int)c,
                           NULL, 0);
            check_clip(allowed(CLIP), "language switch");
        }
    }
    kit_set_language(KIT_US);
    kit_nc_set_language(KIT_NC_US);
    size_t after = __sanitizer_get_current_allocated_bytes();
    begin("language-cycle-memory", 0);
    printf("  open/draw/free cycles: %zu bytes allocated after cycle 2, %zu after cycle %d\n", before, after, cycles);
    CHECK(after <= before + (1u << 20), "repeated open/draw/free cycles grew the heap by %zu bytes",
          after > before ? after - before : 0);
    /* plain open/free of every layout, many times; measured after the
     * first pass, which fills the caches */
    size_t b2 = 0;
    for (int c = 0; c < 20; c++)
        for (int i = 0; i < nlayouts; i++) {
            if (c == 1 && i == 0)
                b2 = __sanitizer_get_current_allocated_bytes();
            KitLayout *l = NULL;
            if (kit_layout_open(layouts[i].file, layouts[i].id, &l) == 0) {
                for (int id = 0; id < 0x40; id++)
                    kit_layout_list(l, id, 5, NULL, NULL);
                kit_layout_draw(&cv, CLIP, 200, 120, l, NULL);
                kit_layout_free(l);
            }
        }
    check_clip(allowed(CLIP), "layout cycles");
    size_t a2 = __sanitizer_get_current_allocated_bytes();
    CHECK(a2 <= b2 + (1u << 20), "layout open/free cycles grew the heap by %zu bytes", a2 > b2 ? a2 - b2 : 0);
}

/* --------------------------------------------------------- ROM states */

static unsigned char *read_file(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *p = n > 0 ? malloc((size_t)n) : NULL;
    if (p && fread(p, 1, (size_t)n, f) != (size_t)n) {
        free(p);
        p = NULL;
    }
    fclose(f);
    *size = p ? (unsigned int)n : 0;
    return p;
}

/* What every ROM state runs: the examples, grammar scenes and every
 * accessor family, fewer rounds. */
static void subset(int scale)
{
    build_vocabulary();
    init_images();
    scene_mutations(scale);
    scene_grammar(40 * scale);
    accessors_assets(16 * scale);
    accessors_nc(16 * scale);
    accessors_display(8 * scale);
    accessors_sprite(16 * scale);
    accessors_layout(16 * scale);
    prim_widgets(4 * scale);
    prim_text(4 * scale);
    prim_view(4 * scale);
}

static int child(const char *rom_path, const char *which)
{
    unsigned int size = 0;
    unsigned char *rom = read_file(rom_path, &size);
    if (!rom)
        return 2;
    snprintf(where, sizeof where, "child %s", which);
    int scale = 3;
    if (strcmp(which, "norom") == 0) {
        free(rom);
        subset(scale);
        CHECK(kit_open(NULL) != 0 && kit_open("/nonexistent") != 0 && kit_open_memory(NULL, 0) != 0, "bad opens");
        subset(1);
        return failures ? 1 : 0;
    } else if (strncmp(which, "trunc:", 6) == 0) {
        const char *arg = which + 6;
        unsigned int n = !strcmp(arg, "half") ? size / 2 : !strcmp(arg, "fullm1") ? size - 1 : (unsigned int)atoi(arg);
        unsigned char *copy = malloc(n ? n : 1);
        memcpy(copy, rom, n);
        free(rom);
        int rc = kit_open_memory(copy, n);
        printf("  child %s: kit_open_memory = %d\n", which, rc);
        subset(scale);
        free(copy);
        return failures ? 1 : 0;
    } else if (strncmp(which, "corrupt:", 8) == 0 || strncmp(which, "hot:", 4) == 0) {
        int k = atoi(strchr(which, ':') + 1);
        begin(which, k);
        if (which[0] == 'c') {
            for (int i = 0; i < 400; i++)
                rom[(unsigned int)next32() % size] = (unsigned char)next32();
        } else {
            /* where the subset reads: header, FNT/FAT, pc.idx, the ARM9
             * static tables, the font, the layouts, menu colours */
            romfs_open(rom, size);
            static const char *const files[] = {"master/pc.idx", "font/font.bin", "menu/dst_bin/menu_color.bin",
                                                "menu/dsl_bin/us/Data_dsl.bin", "menu/dsl_bin/us/shop_menu_dsl.bin",
                                                "menu/nc_rom/us/nc_rom.idx", "char/NaUnitAnimTable.bin",
                                                "battle/bt_title/us/Title_Quest.ebn"};
            struct { unsigned int at, n; } spans[16];
            /* the files themselves, not the header, FNT or FAT (those make
             * the open fail, which trunc and corrupt cover): a NitroFS
             * file where it lies; a file packed in pc.bin found by its
             * first bytes when it is stored raw */
            int ns = 0;
            for (unsigned int f = 0; f < sizeof files / sizeof files[0]; f++) {
                unsigned int fn = 0;
                const unsigned char *p = romfs_file(files[f], &fn);
                if (p && fn) {
                    spans[ns++] = (typeof(spans[0])){(unsigned int)(p - rom), fn};
                    continue;
                }
                unsigned char *copy = romfs_read(files[f], &fn);
                if (copy && fn >= 32) {
                    const unsigned char *hit = memmem(rom, size, copy, 32);
                    if (hit)
                        spans[ns++] = (typeof(spans[0])){(unsigned int)(hit - rom), fn};
                }
                free(copy);
            }
            if (ns == 0)
                spans[ns++] = (typeof(spans[0])){0x200, size - 0x200};
            const unsigned char *st = kit_static(0x0211c338, 64);
            (void)st;
            for (int i = 0; i < 400; i++) {
                int s = below(ns);
                unsigned int at = spans[s].at + (unsigned int)next32() % (spans[s].n ? spans[s].n : 1);
                if (at < size)
                    rom[at] = below(3) ? (unsigned char)next32() : below(2) ? 0xff : 0;
            }
            printf("  child %s: %d spans corrupted\n", which, ns);
        }
        int rc = kit_open_memory(rom, size);
        printf("  child %s: kit_open_memory = %d\n", which, rc);
        subset(scale);
        free(rom);
        return failures ? 1 : 0;
    } else if (strcmp(which, "reopen") == 0 || strcmp(which, "reopen_small") == 0) {
        /* open A, use it, open B (or fail to), free A, use again */
        unsigned char *a = malloc(size), *b = malloc(size);
        memcpy(a, rom, size), memcpy(b, rom, size);
        free(rom);
        kit_open_memory(a, size);
        build_vocabulary();
        init_images();
        accessors_assets(4);
        accessors_layout(4);
        scene_mutations(1);
        int rc = strcmp(which, "reopen") == 0 ? kit_open_memory(b, size) : kit_open_memory(b, 100);
        printf("  child %s: second kit_open_memory = %d; freeing the first image\n", which, rc);
        fflush(stdout);
        free(a);
        /* every module again (B is a byte-identical copy, so this finds
         * pointers kept into A, not stale cached content) */
        subset(1);
        free(b);
        return failures ? 1 : 0;
    }
    free(rom);
    return failures ? 1 : 0;
}

static int spawn_child(const char *self, const char *rom, const char *examples_dir, const char *which)
{
    char *args[] = {(char *)self, (char *)rom, (char *)examples_dir, "--child", (char *)which, NULL};
    pid_t pid;
    fflush(stdout);
    if (posix_spawn(&pid, self, NULL, NULL, args, environ) != 0)
        return -1;
    int status = 0;
    if (waitpid(pid, &status, 0) < 0)
        return -1;
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}

/* ------------------------------------------------------------------ main */

static void on_alarm(int sig)
{
    (void)sig;
    static const char msg[] = "kit_fuzz_test: timeout (a case ran over 20 s)\n";
    write(2, msg, sizeof msg - 1);
    context();
    _exit(3);
}

static double section_start;

static void section(const char *name)
{
    double t = now_ms();
    if (section_start > 0)
        printf("  %.2f s\n", (t - section_start) / 1000);
    section_start = t;
    if (name)
        printf("%s\n", name);
    fflush(stdout);
}

int main(int argc, char **argv)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    __sanitizer_set_death_callback(context);
    signal(SIGALRM, on_alarm);
    if (argc < 3) {
        fprintf(stderr, "usage: kit_fuzz_test ROM EXAMPLES_DIR [--child CASE]\n");
        return 2;
    }
    sentinel_all();
    load_examples(argv[2]);
    if (argc >= 5 && strcmp(argv[3], "--child") == 0) {
        int rc = child(argv[1], argv[4]);
        printf("  child %s: %d checks, %d failures\n", argv[4], checks, failures);
        return rc;
    }
    double t0 = now_ms();
    printf("kit_fuzz_test: seed 0x%x, %d example scenes\n", SEED, nexamples);
    CHECK(nexamples >= 1, "examples found in %s", argv[2]);
    CHECK(kit_open(argv[1]) == 0, "kit_open %s", argv[1]);
    build_vocabulary();
    init_images();
    printf("  %d layouts, %d texture names in the vocabulary\n", nlayouts, ntextures);
    const char *only = getenv("KIT_FUZZ_ONLY");
#define RUN(name, call) \
    if (!only || strstr(name, only)) { \
        section(name); \
        call; \
    }
    RUN("primitives: kit_draw", prim_draw(600));
    RUN("primitives: kit_window", prim_window(500));
    RUN("primitives: kit_widgets", prim_widgets(250));
    RUN("primitives: kit_text", prim_text(500));
    RUN("primitives: kit_screen", prim_screen(500));
    RUN("primitives: kit_view", prim_view(150));
    RUN("primitives: kit_anim", prim_anim(2000));
    RUN("accessors: kit_assets", accessors_assets(300));
    RUN("accessors: kit_nc", accessors_nc(300));
    RUN("accessors: kit_display", accessors_display(150));
    RUN("accessors: kit_sprite", accessors_sprite(300));
    RUN("accessors: kit_layout", accessors_layout(300));
    RUN("accessors: kit_layout_cell_at", layout_cell_reference());
    RUN("scene: boundaries", scene_boundaries());
    RUN("scene: grammar", scene_grammar(10000));
    RUN("scene: mutated examples", scene_mutations(150));
    RUN("scene: random bytes", scene_random_bytes(400));
    RUN("parsers: mutated ROM files", parsers(120));
    RUN("languages and open/free cycles", languages(6));
    if (!only || strstr("rom states", only)) {
        section("rom states (child processes)");
        /* reopen*: open image A, use it, open B (reopen_small: a 100-byte
         * one that fails), free A, use again: nothing may still read A */
        static const char *const cases[] = {"norom",     "trunc:0",   "trunc:512", "trunc:1048576", "trunc:half",
                                            "trunc:fullm1", "corrupt:1", "corrupt:2", "hot:1",     "hot:2",
                                            "hot:3",     "reopen",    "reopen_small"};
        for (unsigned int i = 0; i < sizeof cases / sizeof cases[0]; i++) {
            snprintf(where, sizeof where, "child %s", cases[i]);
            alarm(20); /* each child its own 20 s here, not what the last case left */
            int rc = spawn_child(argv[0], argv[1], argv[2], cases[i]);
            CHECK(rc == 0, "ROM state %s: child exit %d", cases[i], rc);
        }
    }
    section(NULL);
    printf("total %.1f s\n", (now_ms() - t0) / 1000);
    printf("kit_fuzz_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
