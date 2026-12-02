#include "kit_scene.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "font.h"
#include "kit.h"
#include "kit_actor.h"
#include "kit_assets.h"
#include "kit_vfx.h"
#include "kit_display.h"
#include "kit_efx.h"
#include "kit_event_text.h"
#include "kit_fx.h"
#include "kit_layout.h"
#include "kit_map.h"
#include "kit_textfit.h"
#include "kit_theme.h"
#include "kit_nc.h"
#include "kit_sprite.h"
#include "kit_view.h"
#include "kit_screen.h"
#include "kit_widgets.h"

enum { MAX_TOKENS = 48, MAX_ROWS = 64, LINE = 1024 };

typedef struct {
    char *word[MAX_TOKENS];
    char quoted[MAX_TOKENS];
    int count;
} Line;

/* Split TEXT in place: words, "quoted strings" (\" and \\ escaped). */
static void split(char *text, Line *l)
{
    char *p = text;
    l->count = 0;
    while (*p && l->count < MAX_TOKENS) {
        while (*p == ' ' || *p == '\t' || *p == '\r')
            p++;
        if (!*p || (*p == '#' && l->count == 0))
            break;
        /* key="value" keeps its key */
        char *start = p, *out = p;
        int quoted = 0;
        while (*p && (quoted || (*p != ' ' && *p != '\t' && *p != '\r'))) {
            if (*p == '"') {
                quoted = !quoted;
                l->quoted[l->count] = 1;
                p++;
                continue;
            }
            if (*p == '\\' && quoted && (p[1] == '"' || p[1] == '\\'))
                p++;
            *out++ = *p++;
        }
        if (*p)
            p++;
        *out = 0;
        if (out == start && !l->quoted[l->count])
            continue;
        l->word[l->count++] = start;
    }
}

static int is_number(const char *s)
{
    if (*s == '-' || *s == '+')
        s++;
    return *s >= '0' && *s <= '9';
}

/* Positional word I (options, word=value or bare flags, are not counted). */
static const char *pos(const Line *l, int i)
{
    for (int k = 1; k < l->count; k++) {
        const char *w = l->word[k];
        int option = !l->quoted[k] && !is_number(w) && w[0] != '#' && (strchr(w, '=') != NULL);
        if (option)
            continue;
        if (i-- == 0)
            return w;
    }
    return NULL;
}

static int num(const Line *l, int i, int *ok)
{
    const char *w = pos(l, i);
    if (!w || !is_number(w)) {
        *ok = 0;
        return 0;
    }
    return (int)strtol(w, NULL, 0);
}

/* ORIGIN + V, clamped to int: a scene may give any number, and a place
 * past the int range is off the canvas either way. */
static int at(long long origin, long long v)
{
    long long x = origin + v;
    return x < INT_MIN ? INT_MIN : x > INT_MAX ? INT_MAX : (int)x;
}

static const char *opt(const Line *l, const char *key)
{
    size_t n = strlen(key);
    for (int k = 1; k < l->count; k++)
        if (strncmp(l->word[k], key, n) == 0 && l->word[k][n] == '=')
            return l->word[k] + n + 1;
    return NULL;
}

static int opt_int(const Line *l, const char *key, int fallback)
{
    const char *v = opt(l, key);
    return v && is_number(v) ? (int)strtol(v, NULL, 0) : fallback;
}

static int flag(const Line *l, const char *name)
{
    for (int k = 1; k < l->count; k++)
        if (!l->quoted[k] && strcmp(l->word[k], name) == 0)
            return 1;
    return 0;
}

/* #rrggbb or #rrggbbaa as straight components. */
static int parse_color(const char *w, int *r, int *g, int *b, int *a)
{
    if (!w || w[0] != '#')
        return -1;
    size_t n = strlen(w + 1);
    if (n != 6 && n != 8)
        return -1;
    unsigned long v = strtoul(w + 1, NULL, 16);
    if (n == 6)
        v = v << 8 | 0xff;
    *r = (int)(v >> 24 & 255), *g = (int)(v >> 16 & 255), *b = (int)(v >> 8 & 255), *a = (int)(v & 255);
    return 0;
}

static unsigned int color(const char *w, int *ok)
{
    int r, g, b, a;
    if (parse_color(w, &r, &g, &b, &a) != 0) {
        *ok = 0;
        return 0;
    }
    return kit_rgba(r, g, b, a);
}

/* A straight tint (KitPaint, KitFrame). */
static unsigned int tint(const char *w)
{
    int r, g, b, a;
    if (parse_color(w, &r, &g, &b, &a) != 0)
        return 0;
    return (unsigned int)a << 24 | (unsigned int)b << 16 | (unsigned int)g << 8 | (unsigned int)r;
}

static int choose(const char *v, const char *const *names, int count, int fallback)
{
    for (int i = 0; v && i < count; i++)
        if (strcmp(v, names[i]) == 0)
            return i;
    return fallback;
}

static KitFrameStyle frame_style(const Line *l, KitFrameStyle fallback)
{
    static const char *const names[] = {"framed", "full", "list", "plain", "mirror"};
    return (KitFrameStyle)choose(opt(l, "style"), names, 5, fallback);
}

static KitFrame frame_options(const Line *l)
{
    KitFrame f = kit_frame_default();
    f.palette = opt_int(l, "palette", -1);
    f.alpha = opt_int(l, "alpha", 0);
    f.scale = opt_int(l, "scale", 0);
    f.title = opt_int(l, "title", 0);
    f.title2 = opt_int(l, "title2", 0);
    if (opt(l, "color"))
        f.color = tint(opt(l, "color"));
    return f;
}

static int align_of(const Line *l, int fallback)
{
    static const char *const names[] = {"left", "center", "right"};
    return choose(opt(l, "align"), names, 3, fallback);
}

static int device_of(const Line *l, UiDevice *device, UiPadLayout *pad)
{
    *device = UI_DEVICE_GAMEPAD, *pad = UI_PAD_DS;
    const char *v = opt(l, "device");
    return v ? ui_glyph_parse_device(v, device, pad) : 0;
}

static int anchor_of(const char *name, int fallback);

static KitFit fit_of(const char *name)
{
    static const char *const names[] = {"none", "contain", "cover", "stretch", "integer"};
    for (int i = 0; name && i < 5; i++)
        if (strcmp(name, names[i]) == 0)
            return (KitFit)i;
    return KIT_FIT_NONE;
}

static int anchor_of(const char *name, int fallback)
{
    static const char *const names[] = {"topleft", "top", "topright", "", "left", "center", "right", "",
                                        "bottomleft", "bottom", "bottomright"};
    for (int i = 0; name && i < 11; i++)
        if (names[i][0] && strcmp(name, names[i]) == 0)
            return i;
    return fallback;
}

static int glyph_of(const char *name)
{
    static const char *const names[UI_GLYPH_COUNT] = {"A", "B", "X", "Y", "L", "R", "LEFT", "DOWN", "UP", "RIGHT",
                                                      "START", "SELECT"};
    return choose(name, names, UI_GLYPH_COUNT, -1);
}

typedef struct {
    Canvas *c;
    UiRect clip, base_clip;
    int ox, oy;
    unsigned int tick;
    /* a block being collected: list rows, hints, a layout's settings */
    enum { NONE, LIST, HINTS, LAYOUT } block;
    Line head;
    char head_text[LINE];
    KitRow rows[MAX_ROWS];
    KitHint hints[MAX_ROWS];
    char *strings[MAX_ROWS * 2];
    int nstrings, count;
    KitLayout *layout;
    int failed;
    unsigned char book[4096]; /* a book message (kit_book_message copies it) */
} Scene;

/* ---------------------------------------- decoded map and effect pictures */

/* kit_map and kit_efx hand out owned bitmaps: the scene keeps the ones it
 * drew, so a scene redrawn every frame decodes each once. Least recently
 * used out first; emptied when another ROM is opened. A picture is used
 * inside the command that asked for it, so an eviction by a later lookup
 * frees nothing still being drawn. */
enum { PIC_MAPTEX, PIC_EFXTEX, PIC_EFXSPRITE, PIC_EFXOAM, PIC_EFXBG };

typedef struct {
    int kind, a, b, c;
    unsigned long used;
    KitBitmap bmp;
} Picture;

static struct {
    Picture e[KIT_SCENE_CACHE_PICTURES];
    int count;
    long bytes;
    unsigned long clock, decodes;
    unsigned int opened;
} pics;

static void pictures_forget(void)
{
    for (int i = 0; i < pics.count; i++)
        kit_bitmap_free(&pics.e[i].bmp);
    pics.count = 0, pics.bytes = 0;
}

static long picture_bytes(const KitBitmap *b)
{
    return (long)b->img.w * b->img.h * (long)sizeof *b->px;
}

/* The picture KIND names by A, B, C (kit_map_texture, kit_efx_*_image), or
 * NULL when it does not decode. Valid until the next call. */
static const UiImage *picture(int kind, int a, int b, int c)
{
    if (pics.opened != kit_open_count()) {
        pictures_forget();
        pics.opened = kit_open_count();
    }
    if (!kit_ready())
        return NULL;
    for (int i = 0; i < pics.count; i++) {
        Picture *p = &pics.e[i];
        if (p->kind == kind && p->a == a && p->b == b && p->c == c) {
            p->used = ++pics.clock;
            return &p->bmp.img;
        }
    }
    KitBitmap bmp = {{0, 0, NULL}, NULL};
    int rc = -1, first = 0;
    switch (kind) {
    case PIC_MAPTEX: rc = kit_map_texture(a, b, c, &bmp); break;
    case PIC_EFXTEX: rc = kit_efx_texture_image(a, b, &bmp); break;
    case PIC_EFXSPRITE:
        rc = kit_efx_sprite_frame(a, b, c, &first, NULL) < 0 ? -1 : kit_efx_sprite_image(a, b, first, &bmp);
        break;
    case PIC_EFXOAM: rc = kit_efx_oam_image(a, b, c, -1, &bmp, NULL, NULL); break;
    case PIC_EFXBG: rc = kit_efx_bg3_image(a, b, &bmp); break;
    default: break;
    }
    pics.decodes++;
    if (rc != 0 || !bmp.px || bmp.img.w <= 0 || bmp.img.h <= 0) {
        kit_bitmap_free(&bmp);
        return NULL;
    }
    long size = picture_bytes(&bmp);
    while (pics.count > 0 && (pics.count >= KIT_SCENE_CACHE_PICTURES || pics.bytes + size > KIT_SCENE_CACHE_BYTES)) {
        int old = 0;
        for (int i = 1; i < pics.count; i++)
            if (pics.e[i].used < pics.e[old].used)
                old = i;
        pics.bytes -= picture_bytes(&pics.e[old].bmp);
        kit_bitmap_free(&pics.e[old].bmp);
        pics.e[old] = pics.e[--pics.count];
    }
    Picture *p = &pics.e[pics.count++];
    *p = (Picture){kind, a, b, c, ++pics.clock, bmp};
    pics.bytes += size;
    return &p->bmp.img;
}

void kit_scene_cache_info(int *pictures, long *bytes, unsigned long *decodes)
{
    if (pics.opened != kit_open_count()) {
        pictures_forget();
        pics.opened = kit_open_count();
    }
    if (pictures)
        *pictures = pics.count;
    if (bytes)
        *bytes = pics.bytes;
    if (decodes)
        *decodes = pics.decodes;
}

/* A number word as an int, clamped. */
static int whole(const char *w)
{
    long v = strtol(w, NULL, 0);
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

/* An effect file: its index, or a game path (kit_efx_find). */
static int efx_file(const char *w)
{
    return is_number(w) ? whole(w) : kit_efx_find(w);
}

/* N numbers separated by ':' and nothing else; 0 on success. */
static int fields(const char *v, int *out, int n)
{
    for (int i = 0; i < n; i++) {
        char *end;
        if (!is_number(v))
            return -1;
        long x = strtol(v, &end, 0);
        if (end == v || x < INT_MIN || x > INT_MAX || *end != (i + 1 < n ? ':' : 0))
            return -1;
        out[i] = (int)x;
        v = end + 1;
    }
    return 0;
}

/* The game text an option names in place of a line's "markup":
 * event=FILE:INDEX (kit_event_message) or book=quest|rumor|notice:ENTRY:INDEX
 * (kit_book_message), in the kit's language. 0 when the line names none; 1
 * with *TEXT and *LENGTH (the bytes to draw, the closing code's argument
 * included) when it names one that loads; -1 when it does not load, or the
 * line also has a quoted word that is not key="value" (markup). Its bare
 * words stay flags. */
static int text_source(Scene *s, const Line *l, const unsigned char **text, int *length)
{
    static const char *const books[KIT_BOOK_COUNT] = {"quest", "rumor", "notice"};
    const char *ev = opt(l, "event"), *bk = opt(l, "book");
    *text = NULL, *length = 0;
    if (!ev && !bk)
        return 0;
    if (ev && bk)
        return -1;
    for (int k = 1; k < l->count; k++) {
        const char *w = l->word[k];
        while ((*w >= 'a' && *w <= 'z') || (*w >= '0' && *w <= '9'))
            w++;
        if (l->quoted[k] && !(w > l->word[k] && *w == '='))
            return -1;
    }
    int f[2], n = -1;
    const unsigned char *t = NULL;
    if (ev) {
        if (fields(ev, f, 2) == 0)
            t = kit_event_message(kit_language(), f[0], f[1], &n);
    } else {
        const char *colon = strchr(bk, ':');
        int book = -1;
        for (int i = 0; colon && i < KIT_BOOK_COUNT; i++)
            if (strlen(books[i]) == (size_t)(colon - bk) && strncmp(bk, books[i], (size_t)(colon - bk)) == 0)
                book = i;
        if (book >= 0 && fields(colon + 1, f, 2) == 0) {
            n = kit_book_message((KitBook)book, kit_language(), f[0], f[1], s->book, (int)sizeof s->book);
            t = n >= 0 ? s->book : NULL;
        }
    }
    if (!t || n < 0)
        return -1;
    *text = t, *length = n + 1;
    return 1;
}

static char *keep(Scene *s, const char *text)
{
    if (!text || s->nstrings >= MAX_ROWS * 2)
        return NULL;
    size_t n = strlen(text) + 1;
    char *copy = malloc(n);
    if (copy)
        memcpy(copy, text, n), s->strings[s->nstrings++] = copy;
    return copy;
}

static UiRect rect4(const Scene *s, const Line *l, int first, int *ok)
{
    UiRect r = {at(s->ox, num(l, first, ok)), at(s->oy, num(l, first + 1, ok)), num(l, first + 2, ok),
                num(l, first + 3, ok)};
    return r;
}

static KitPaint paint_of(const Line *l)
{
    KitPaint p = kit_paint();
    const char *f = opt(l, "flip");
    if (f)
        p.flip = (strchr(f, 'x') ? KIT_FLIP_X : 0) | (strchr(f, 'y') ? KIT_FLIP_Y : 0);
    p.alpha = opt_int(l, "alpha", 255);
    if (opt(l, "tint"))
        p.tint = tint(opt(l, "tint"));
    return p;
}

/* Finish the open block: draw what was collected. */
static int flush(Scene *s)
{
    int ok = 1, failures = 0;
    Line *l = &s->head;
    if (s->block == LIST) {
        KitList list = kit_list_default();
        list.style = frame_style(l, KIT_FRAME_LIST);
        list.frame = frame_options(l);
        if (flag(l, "themed")) {
            KitList themed = kit_theme_list(NULL);
            list.style = opt(l, "style") ? list.style : themed.style;
            list.frame = themed.frame;
        }
        list.selected = opt_int(l, "selected", -1);
        list.first = opt_int(l, "first", 0);
        list.visible = opt_int(l, "visible", 0);
        list.header = opt_int(l, "header", 0);
        list.modal = flag(l, "modal");
        list.scrollbar = !flag(l, "noscroll");
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_list_window(s->c, s->clip, r, s->rows, s->count, &list);
    } else if (s->block == HINTS) {
        KitHints o = {UI_DEVICE_GAMEPAD, UI_PAD_DS, 0, opt_int(l, "ink", 0), flag(l, "left") ? KIT_LEFT : KIT_RIGHT};
        ok = device_of(l, &o.device, &o.pad) == 0;
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_hint_bar(s->c, s->clip, r, s->hints, s->count, &o, NULL);
    } else if (s->block == LAYOUT && s->layout) {
        KitLayoutDraw d = {0, 0, opt_int(l, "opacity", 0), s->tick, flag(l, "waves")};
        int x = at(s->ox, num(l, 2, &ok)), y = at(s->oy, num(l, 3, &ok));
        if (ok && opt(l, "fit")) {
            UiRect area = {x, y, opt_int(l, "w", at(UI_W, -(long long)x)), opt_int(l, "h", at(UI_H, -(long long)y))};
            ok = kit_view_layout(s->c, s->clip, area, fit_of(opt(l, "fit")), anchor_of(opt(l, "at"), KIT_AT_CENTERED),
                                 s->layout, &d).w > 0;
        } else if (ok)
            failures = flag(l, "origin") ? kit_layout_draw_at(s->c, s->clip, x, y, s->layout, &d)
                                         : kit_layout_draw(s->c, s->clip, x, y, s->layout, &d);
        kit_layout_free(s->layout);
        s->layout = NULL;
    }
    for (int i = 0; i < s->nstrings; i++)
        free(s->strings[i]);
    s->nstrings = s->count = 0;
    s->block = NONE;
    return ok && failures == 0 ? 0 : -1;
}

static int cell_text(void *user, KitLayout *cell, int item)
{
    (void)user;
    for (int i = 0; i < kit_layout_count(cell); i++)
        if (kit_layout_at(cell, i)->e.kind == DSL_TEXT)
            kit_layout_format(cell, kit_layout_at(cell, i)->e.id, "Item %d", item + 1);
    return 1;
}

/* A line inside a block; 1 when it was one. */
static int block_line(Scene *s, const Line *l, int *result)
{
    const char *cmd = l->word[0];
    int ok = 1;
    *result = 0;
    if (s->block == LIST && strcmp(cmd, "row") == 0) {
        if (s->count < MAX_ROWS) {
            KitRow *row = &s->rows[s->count++];
            *row = (KitRow){keep(s, pos(l, 0) ? pos(l, 0) : ""), NULL, flag(l, "disabled"), opt_int(l, "icon", -1)};
            /* the second quoted word is the value */
            int seen = 0;
            for (int k = 1; k < l->count; k++)
                if (l->quoted[k] && seen++ == 1)
                    row->value = keep(s, l->word[k]);
        }
        return 1;
    }
    if (s->block == HINTS && strcmp(cmd, "hint") == 0) {
        int g = glyph_of(pos(l, 0));
        if (g < 0 || s->count >= MAX_ROWS)
            *result = -1;
        else
            s->hints[s->count++] = (KitHint){(UiGlyph)g, keep(s, pos(l, 1) ? pos(l, 1) : "")};
        return 1;
    }
    if (s->block == LAYOUT && strcmp(cmd, "set") == 0) {
        int id = num(l, 0, &ok);
        KitLayout *y = s->layout;
        KitElement *e = ok ? kit_layout_find(y, id) : NULL;
        if (!e) {
            *result = -1;
            return 1;
        }
        if (opt(l, "show"))
            kit_layout_show(y, id, opt_int(l, "show", 1));
        if (opt(l, "text"))
            ok = ok && kit_layout_markup(y, id, opt(l, "text"));
        if (opt(l, "ink"))
            e->ink = opt_int(l, "ink", 0);
        if (opt(l, "number"))
            ok = ok && kit_layout_number(y, id, opt_int(l, "number", 0), -1);
        if (opt(l, "rect"))
            e->e.rect = opt_int(l, "rect", 0);
        if (opt(l, "palette"))
            e->e.palette = opt_int(l, "palette", 0);
        if (opt(l, "percent"))
            kit_layout_percent(y, id, opt_int(l, "percent", 100));
        if (opt(l, "opacity"))
            kit_layout_opacity(y, id, opt_int(l, "opacity", 31));
        if (opt(l, "dim"))
            kit_layout_dim(y, id, opt_int(l, "dim", 1));
        if (opt(l, "tint"))
            e->tint = tint(opt(l, "tint"));
        e->e.x = opt_int(l, "x", e->e.x), e->e.y = opt_int(l, "y", e->e.y);
        e->e.w = opt_int(l, "w", e->e.w), e->e.h = opt_int(l, "h", e->e.h);
        if (opt(l, "items"))
            ok = ok && kit_layout_list(y, id, opt_int(l, "items", 0), cell_text, NULL);
        if (opt(l, "select"))
            ok = ok && kit_layout_select(y, id, opt_int(l, "select", 0));
        *result = ok ? 0 : -1;
        return 1;
    }
    return 0;
}

static int command(Scene *s, Line *l, const char *raw)
{
    const char *cmd = l->word[0];
    int ok = 1, result = 0;
    Canvas *c = s->c;
    if (s->block != NONE) {
        if (block_line(s, l, &result))
            return result;
        result = flush(s);
    }
    int x = 0, y = 0;
    /* text, textbox, messagebox, dialogue: game text in place of markup */
    const unsigned char *source = NULL;
    int source_length = 0, sourced = 0;
    if (strcmp(cmd, "text") == 0 || strcmp(cmd, "textbox") == 0 || strcmp(cmd, "messagebox") == 0 ||
        strcmp(cmd, "dialogue") == 0) {
        sourced = text_source(s, l, &source, &source_length);
        ok = sourced >= 0 && (sourced > 0 || pos(l, 4));
    }
    if (strcmp(cmd, "origin") == 0) {
        s->ox = num(l, 0, &ok), s->oy = num(l, 1, &ok);
        return ok ? result : -1;
    }
    if (strcmp(cmd, "anchor") == 0 || strcmp(cmd, "ds") == 0) {
        int first = cmd[0] == 'a' ? 2 : 0, w = KIT_DS_W, h = KIT_DS_H;
        if (cmd[0] == 'a')
            w = num(l, 0, &ok), h = num(l, 1, &ok);
        int at = anchor_of(pos(l, first), -1), dx = 0, dy = 0, has = 1;
        num(l, first + 1, &has);
        if (has)
            dx = num(l, first + 1, &ok), dy = num(l, first + 2, &ok);
        if (!ok || at < 0)
            return -1;
        UiRect r = kit_place(w, h, kit_canvas(), at, dx, dy);
        s->ox = r.x, s->oy = r.y;
        return result;
    }
    if (strcmp(cmd, "clip") == 0) {
        if (flag(l, "off"))
            s->clip = s->base_clip;
        else
            s->clip = ui_rect_intersect(s->base_clip, rect4(s, l, 0, &ok));
        return ok ? result : -1;
    }
    if (strcmp(cmd, "list") == 0 || strcmp(cmd, "hints") == 0 || strcmp(cmd, "layout") == 0) {
        s->block = cmd[0] == 'l' && cmd[1] == 'i' ? LIST : cmd[0] == 'h' ? HINTS : LAYOUT;
        /* keep the head line's words alive until the block ends */
        snprintf(s->head_text, sizeof s->head_text, "%s", raw);
        memset(&s->head, 0, sizeof s->head);
        split(s->head_text, &s->head);
        if (s->block == LAYOUT) {
            const char *file = pos(l, 0);
            int id = num(l, 1, &ok);
            if (!file || !ok || kit_layout_open(file, id, &s->layout) != 0) {
                s->block = NONE;
                return -1;
            }
        }
        return result;
    }
    if (strcmp(cmd, "fill") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        unsigned int col = color(pos(l, 4), &ok);
        if (ok)
            kit_fill(c, s->clip, r, col);
    } else if (strcmp(cmd, "gradient") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        unsigned int from = color(pos(l, 4), &ok), to = color(pos(l, 5), &ok);
        if (ok)
            kit_gradient(c, s->clip, r, from, to, flag(l, "horizontal"), !flag(l, "smooth"));
    } else if (strcmp(cmd, "outline") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        unsigned int col = color(pos(l, 4), &ok);
        if (ok)
            kit_outline(c, s->clip, r, opt_int(l, "t", 1), col);
    } else if (strcmp(cmd, "line") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        unsigned int col = color(pos(l, 4), &ok);
        if (ok)
            kit_line(c, s->clip, r.x, r.y, at(s->ox, r.w), at(s->oy, r.h), col);
    } else if (strcmp(cmd, "dim") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_screen_dim(c, s->clip, r, opt_int(l, "alpha", 16));
    } else if (strcmp(cmd, "brightness") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int level = num(l, 4, &ok);
        if (ok)
            kit_brightness(c, s->clip, r, level);
    } else if (strcmp(cmd, "frame") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        KitFrame f = frame_options(l);
        if (ok)
            kit_frame(c, s->clip, r, frame_style(l, KIT_FRAME_FRAMED), &f);
    } else if (strcmp(cmd, "message") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int w = num(l, 2, &ok);
        KitFrame f = frame_options(l);
        if (ok)
            kit_message_frame(c, s->clip, x, y, w, flag(l, "right"), &f);
    } else if (strcmp(cmd, "messagebox") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        KitMessage m = {opt_int(l, "placement", 0), opt_int(l, "face", 0), flag(l, "flip"), opt_int(l, "reveal", -1),
                        flag(l, "more"), opt_int(l, "page", 0), s->tick, -1, opt_int(l, "width", 0)};
        if (ok && sourced)
            kit_message_window(c, s->clip, r, source, source_length, &m);
        else if (ok)
            kit_message_window_markup(c, s->clip, r, pos(l, 4), &m);
    } else if (strcmp(cmd, "textbox") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        KitBox b = kit_box_default();
        b.style = frame_style(l, KIT_FRAME_FRAMED);
        b.frame = frame_options(l);
        b.centered = flag(l, "center"), b.modal = flag(l, "modal"), b.ink = opt_int(l, "ink", 0);
        b.tick = s->tick;
        if (ok && sourced)
            kit_text_box_in(c, s->clip, r, source, source_length, &b);
        else if (ok) {
            unsigned char bytes[1024];
            int n = kit_text_encode(pos(l, 4), bytes, sizeof bytes);
            kit_text_box_in(c, s->clip, r, bytes, n > 0 ? n : 0, &b);
        }
    } else if (strcmp(cmd, "text") == 0) {
        static const char *const valigns[] = {"top", "middle", "bottom"};
        UiRect r = rect4(s, l, 0, &ok);
        KitTextStyle st = kit_text_style(opt_int(l, "ink", 0), align_of(l, KIT_LEFT));
        st.valign = choose(opt(l, "valign"), valigns, 3, KIT_MIDDLE);
        st.wrap = flag(l, "wrap"), st.shadow = flag(l, "shadow");
        st.alpha = opt_int(l, "alpha", 0), st.reveal = opt_int(l, "reveal", -1);
        st.tick = s->tick;
        unsigned int colors[4];
        if (opt(l, "color") && font_palette_colors(st.ink, colors) == 0) {
            colors[3] = color(opt(l, "color"), &ok);
            st.colors = colors;
        }
        if (ok && sourced)
            kit_text_draw(c, s->clip, r, source, source_length, &st);
        else if (ok)
            kit_text_markup(c, s->clip, r, pos(l, 4), &st);
    } else if (strcmp(cmd, "piece") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        const char *name = pos(l, 2);
        int rect = num(l, 3, &ok), w = opt_int(l, "w", 0), h = opt_int(l, "h", 0);
        ok = ok && name;
        if (ok && w > 0 && h > 0)
            ok = kit_sprite_fit(c, s->clip, (UiRect){x, y, w, h}, name, rect, opt_int(l, "palette", 0), paint_of(l)) == 0;
        else if (ok)
            ok = kit_sprite(c, s->clip, x, y, name, rect, opt_int(l, "palette", 0), paint_of(l)) == 0;
    } else if (strcmp(cmd, "backdrop") == 0) {
        static const char *const modes[] = {"center", "cover", "contain", "stretch", "tile", "extend", "mirror"};
        UiRect r = rect4(s, l, 0, &ok);
        const char *name = pos(l, 4);
        UiImage img;
        int palette = opt_int(l, "palette", 0);
        ok = ok && name && (art_ui_texture_palette(name, palette, &img) == 0 || art_ui_texture(name, &img) == 0);
        if (ok)
            kit_backdrop(c, s->clip, r, &img, (KitBackdrop)choose(opt(l, "mode"), modes, 7, KIT_BACKDROP_COVER),
                         anchor_of(opt(l, "at"), KIT_AT_CENTERED), paint_of(l));
    } else if (strcmp(cmd, "image") == 0) {
        static const char *const modes[] = {"center", "cover", "contain", "stretch", "tile", "extend", "mirror"};
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        const char *kind = pos(l, 2), *arg = pos(l, 3);
        UiImage img = {0, 0, NULL};
        int has = 1, second = num(l, 4, &has), third_ok = 1, third = num(l, 5, &third_ok), ax, ay;
        ok = ok && kind && arg;
        kit_nc_set_language(kit_language()); /* the scene's language is the kit's */
        if (!ok)
            ;
        else if (strcmp(kind, "texture") == 0)
            ok = (has ? art_ui_texture_palette(arg, second, &img) : art_ui_texture(arg, &img)) == 0;
        else if (strcmp(kind, "scene") == 0)
            ok = is_number(arg) && kit_nc_scene(atoi(arg), &img, NULL) == 0, img.h = ok && flag(l, "screen") ? KIT_DS_H : img.h;
        else if (strcmp(kind, "ncsprite") == 0) {
            int entry = (int)strtol(arg, NULL, 0), bpp, palette;
            ok = is_number(arg) && has && kit_nc_sprite_format(entry, &bpp, &palette) == 0 &&
                 kit_nc_sprite(entry, second, palette, &img, &ax, &ay) == 0;
        } else if (strcmp(kind, "job") == 0)
            ok = is_number(arg) && kit_nc_job_label(atoi(arg), &img) == 0;
        else if (strcmp(kind, "tex") == 0)
            ok = kit_memtex(arg, &img) == 0;
        else if (strcmp(kind, "area") == 0)
            ok = is_number(arg) && kit_worldmap_area(atoi(arg), has ? (unsigned int)second : 0, &img) == 0;
        else if (strcmp(kind, "node") == 0)
            ok = is_number(arg) && kit_node_gra(atoi(arg), &img) == 0;
        else if (strcmp(kind, "cel") == 0) {
            KitCel cel;
            ok = has && kit_cel(arg, second, NULL, &cel, &img) == 0;
        } else if (strcmp(kind, "frame") == 0)
            ok = is_number(arg) && has &&
                 kit_sprite_frame_image((int)strtol(arg, NULL, 0), second, third_ok ? third : 0, &img, &ax, &ay) == 0;
        else if (strcmp(kind, "glyph") == 0)
            ok = is_number(arg) && kit_glyph_image((unsigned int)strtol(arg, NULL, 0), has ? second : 0, &img) == 0;
        else if (strcmp(kind, "maptex") == 0 || strcmp(kind, "efxtex") == 0 || strcmp(kind, "efxbg") == 0 ||
                 strcmp(kind, "efxsprite") == 0 || strcmp(kind, "efxoam") == 0) {
            /* decoded once and kept (picture above) */
            int pic = kind[0] == 'm'   ? PIC_MAPTEX
                      : kind[3] == 't' ? PIC_EFXTEX
                      : kind[3] == 'b' ? PIC_EFXBG
                      : kind[3] == 's' ? PIC_EFXSPRITE
                                       : PIC_EFXOAM;
            int three = pic == PIC_EFXSPRITE || pic == PIC_EFXOAM;
            const UiImage *p = NULL;
            if (pic == PIC_MAPTEX && is_number(arg) && has)
                p = picture(pic, whole(arg), second, third_ok ? third : 0);
            else if (pic != PIC_MAPTEX && has && (third_ok || !three))
                p = picture(pic, efx_file(arg), second, three ? third : 0);
            ok = p != NULL;
            if (p)
                img = *p;
        } else
            ok = 0;
        ok = ok && img.px && img.w > 0;
        int w = opt_int(l, "w", 0), h = opt_int(l, "h", 0);
        if (ok && w > 0 && h > 0)
            kit_backdrop(c, s->clip, (UiRect){x, y, w, h}, &img, (KitBackdrop)choose(opt(l, "mode"), modes, 7, KIT_BACKDROP_STRETCH),
                         anchor_of(opt(l, "at"), KIT_AT_CENTERED), paint_of(l));
        else if (ok)
            kit_image(c, s->clip, x, y, &img, paint_of(l));
    } else if (strcmp(cmd, "sprite") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int set = num(l, 2, &ok), anim = num(l, 3, &ok);
        int flags = KIT_SPRITE_DIRECTION(opt_int(l, "direction", 0)) | (flag(l, "once") ? KIT_SPRITE_ONCE : 0);
        ok = ok && kit_sprite_draw(c, s->clip, x, y, set, anim, (unsigned int)opt_int(l, "tick", (int)s->tick),
                                   opt_int(l, "palette", 0), flags, paint_of(l)) == 0;
    } else if (strcmp(cmd, "actor") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int set = num(l, 2, &ok), anim = num(l, 3, &ok);
        KitActor a = kit_actor(set, anim, opt_int(l, "palette", 0),
                               KIT_SPRITE_DIRECTION(opt_int(l, "direction", 0)) | (flag(l, "once") ? KIT_SPRITE_ONCE : 0));
        a.scale_x = opt_int(l, "sx", opt_int(l, "scale", 256)), a.scale_y = opt_int(l, "sy", opt_int(l, "scale", 256));
        a.lift = opt_int(l, "lift", 0), a.shadow = opt_int(l, "shadow", a.shadow);
        a.flash = opt_int(l, "flash", 0), a.alpha = opt_int(l, "alpha", 255);
        a.gray = opt_int(l, "gray", 0), a.dissolve = opt_int(l, "dissolve", 0);
        a.hidden = a.alpha <= 0;
        a.trail = opt_int(l, "trail", 0), a.trail_dx = opt_int(l, "tdx", 0), a.trail_dy = opt_int(l, "tdy", 0);
        a.trail_ticks = opt_int(l, "tticks", 0);
        if (opt(l, "outline"))
            a.outline = color(opt(l, "outline"), &ok);
        if (opt(l, "flashcolor"))
            a.flash_color = color(opt(l, "flashcolor"), &ok);
        ok = ok && set >= 0 && set < kit_sprite_set_count();
        if (ok)
            kit_actor_draw(c, s->clip, x, y, &a, (unsigned int)opt_int(l, "tick", (int)s->tick));
    } else if (strcmp(cmd, "glow") == 0 || strcmp(cmd, "ring") == 0 || strcmp(cmd, "shockwave") == 0 || strcmp(cmd, "rays") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int radius = num(l, 2, &ok), strength = opt_int(l, "strength", 256);
        unsigned int col = color(pos(l, 3), &ok);
        if (!ok)
            ;
        else if (cmd[0] == 'g')
            kit_glow(c, s->clip, x, y, radius, col, strength);
        else if (cmd[1] == 'i')
            kit_ring(c, s->clip, x, y, radius, opt_int(l, "thickness", 3), col, strength);
        else if (cmd[0] == 's')
            kit_shockwave(c, s->clip, x, y, opt_int(l, "tick", (int)s->tick), opt_int(l, "duration", 30), radius, col);
        else
            kit_rays(c, s->clip, x, y, radius, opt_int(l, "count", 8), (unsigned int)opt_int(l, "tick", (int)s->tick),
                     opt_int(l, "period", 480), col, strength);
    } else if (strcmp(cmd, "slash") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int radius = num(l, 2, &ok);
        unsigned int col = color(pos(l, 3), &ok);
        if (ok)
            kit_slash(c, s->clip, x, y, radius, opt_int(l, "from", 640), opt_int(l, "sweep", 400), opt_int(l, "tick", (int)s->tick),
                      opt_int(l, "duration", 14), col);
    } else if (strcmp(cmd, "bolt") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int x1 = at(s->ox, num(l, 2, &ok)), y1 = at(s->oy, num(l, 3, &ok));
        unsigned int col = color(pos(l, 4), &ok);
        if (ok)
            kit_bolt(c, s->clip, x, y, x1, y1, (unsigned int)opt_int(l, "seed", (int)(s->tick / 3)), col, opt_int(l, "strength", 256));
    } else if (strcmp(cmd, "zoom") == 0 || strcmp(cmd, "aberration") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int amount = num(l, 4, &ok);
        if (ok && cmd[0] == 'z')
            kit_zoom(c, s->clip, r, opt_int(l, "cx", at(r.x, r.w / 2)), opt_int(l, "cy", at(r.y, r.h / 2)), amount);
        else if (ok)
            kit_aberration(c, s->clip, r, amount);
    } else if (strcmp(cmd, "speedlines") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        unsigned int col = color(pos(l, 4), &ok);
        if (ok)
            kit_speedlines(c, s->clip, r, opt_int(l, "cx", at(r.x, r.w / 2)), opt_int(l, "cy", at(r.y, r.h / 2)), opt_int(l, "inner", 70),
                           opt_int(l, "count", 40), (unsigned int)opt_int(l, "tick", (int)s->tick), col, opt_int(l, "strength", 160));
    } else if (strcmp(cmd, "bloom") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_bloom(c, s->clip, r, opt_int(l, "threshold", 170), opt_int(l, "radius", 4), opt_int(l, "strength", 140));
    } else if (strcmp(cmd, "particles") == 0) {
        static const char *const names[] = {"sparkle", "embers", "motes", "rain", "snow", "confetti", "heal", "burst", "dust"};
        UiRect r = rect4(s, l, 0, &ok);
        int kind = choose(pos(l, 4), names, KIT_PARTICLE_COUNT, -1);
        ok = ok && kind >= 0;
        if (ok) {
            KitEmitter e = kit_emitter((KitParticleKind)kind, r);
            e.count = opt_int(l, "count", e.count), e.seed = (unsigned int)opt_int(l, "seed", 1);
            e.life = opt_int(l, "life", e.life), e.speed = opt_int(l, "speed", 256), e.size = opt_int(l, "size", 1);
            if (opt(l, "color"))
                e.color[0] = e.color[1] = color(opt(l, "color"), &ok);
            if (opt(l, "color2"))
                e.color[1] = color(opt(l, "color2"), &ok);
            e.additive = flag(l, "add") ? 1 : flag(l, "paint") ? 0 : e.additive;
            if (ok)
                kit_particles(c, s->clip, &e, opt_int(l, "tick", (int)s->tick));
        }
    } else if (strcmp(cmd, "popup") == 0) {
        static const char *const kinds[] = {"damage", "heal", "critical", "miss"};
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        const char *what = pos(l, 2);
        KitPopupKind kind = (KitPopupKind)choose(opt(l, "kind"), kinds, KIT_POPUP_COUNT, KIT_POPUP_DAMAGE);
        int at = opt_int(l, "tick", (int)s->tick);
        ok = ok && what;
        if (ok && is_number(what))
            kit_popup_number(c, s->clip, x, y, strtol(what, NULL, 0), kind, at);
        else if (ok)
            kit_popup_text(c, s->clip, x, y, what, opt_int(l, "ink", 17), kind, at);
    } else if (strcmp(cmd, "display") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        const char *which = pos(l, 2);
        static const char *const codes[KIT_LANGUAGES] = {"us", "de", "es", "fr"};
        KitDisplay *d = malloc(sizeof *d);
        ok = ok && which && d &&
             (is_number(which) ? kit_display_open((int)strtol(which, NULL, 0), codes[kit_language()], d)
                               : kit_display_open_name(which, codes[kit_language()], d)) == 0;
        if (ok) {
            KitDisplayDraw o = kit_display_draw_default();
            o.variant = opt_int(l, "variant", 0);
            if (opt(l, "number"))
                kit_display_number(d, opt_int(l, "number", 0));
            if (opt(l, "fit")) {
                UiRect area = {x, y, opt_int(l, "w", at(UI_W, -(long long)x)), opt_int(l, "h", at(UI_H, -(long long)y))};
                ok = kit_view_display(c, s->clip, area, fit_of(opt(l, "fit")), anchor_of(opt(l, "at"), KIT_AT_CENTERED), d,
                                      opt_int(l, "tick", (int)s->tick), &o).w > 0;
            } else
                kit_display_draw(c, s->clip, x, y, d, opt_int(l, "tick", (int)s->tick), &o);
        }
        free(d);
    } else if (strcmp(cmd, "theme") == 0) {
        const KitTheme *t = kit_theme_named(pos(l, 0));
        ok = t != NULL;
        if (ok)
            kit_theme_set(t);
    } else if (strcmp(cmd, "ground") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_theme_backdrop(c, s->clip, r, NULL);
    } else if (strcmp(cmd, "window") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok && flag(l, "modal"))
            kit_screen_dim(c, s->clip, (UiRect){0, 0, UI_W, UI_H}, kit_theme_current()->dim);
        if (ok)
            kit_theme_window(c, s->clip, r, pos(l, 4), NULL);
    } else if (strcmp(cmd, "bar") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int value = num(l, 4, &ok), max = num(l, 5, &ok);
        if (ok)
            kit_theme_gauge(c, s->clip, r, value, max, NULL);
    } else if (strcmp(cmd, "say") == 0) {
        static const char *const roles[] = {"body", "selected", "value", "title", "muted"};
        static const char *const fits[] = {"clip", "ellipsis", "marquee"};
        UiRect r = rect4(s, l, 0, &ok);
        KitTextStyle st = kit_theme_text(NULL, (KitRole)choose(opt(l, "role"), roles, 5, KIT_ROLE_BODY), align_of(l, KIT_LEFT));
        if (opt(l, "ink"))
            st.ink = opt_int(l, "ink", 0);
        st.tick = s->tick;
        ok = ok && pos(l, 4) &&
             kit_text_fitted(c, s->clip, r, pos(l, 4), &st, (KitTextFit)choose(opt(l, "fit"), fits, 3, KIT_TEXT_ELLIPSIS),
                             (unsigned int)opt_int(l, "tick", (int)s->tick)) >= 0;
    } else if (strcmp(cmd, "blur") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_fx_blur(c, s->clip, r, opt_int(l, "radius", 4), opt_int(l, "passes", 2));
    } else if (strcmp(cmd, "mosaic") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int size = num(l, 4, &ok);
        if (ok)
            kit_fx_mosaic(c, s->clip, r, size);
    } else if (strcmp(cmd, "desaturate") == 0 || strcmp(cmd, "vignette") == 0 || strcmp(cmd, "scanlines") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok && cmd[0] == 'd')
            kit_fx_desaturate(c, s->clip, r, opt_int(l, "amount", KIT_FX_ONE));
        else if (ok && cmd[0] == 'v')
            kit_fx_vignette(c, s->clip, r, opt_int(l, "inner", 128), opt_int(l, "strength", 160));
        else if (ok)
            kit_fx_scanlines(c, s->clip, r, opt_int(l, "strength", 64));
    } else if (strcmp(cmd, "tint") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        unsigned int col = color(pos(l, 4), &ok);
        if (ok)
            kit_fx_tint(c, s->clip, r, col, opt_int(l, "amount", 128));
    } else if (strcmp(cmd, "shadow") == 0) {
        /* a soft shadow under a box, as under a window: draw before the window */
        UiRect r = rect4(s, l, 0, &ok);
        int blur = opt_int(l, "blur", 4), dx = opt_int(l, "dx", 3), dy = opt_int(l, "dy", 4);
        ok = ok && r.w > 0 && r.h > 0 && r.w <= UI_W && r.h <= UI_H;
        KitBitmap box;
        if (ok && kit_bitmap_new(&box, r.w, r.h) == 0) {
            for (int i = 0; i < r.w * r.h; i++)
                box.px[i] = 0xff000000u;
            kit_fx_shadow(c, s->clip, r.x, r.y, &box.img, dx, dy, blur, (unsigned int)(opt_int(l, "alpha", 120) & 0xff) << 24);
            kit_bitmap_free(&box);
        }
    } else if (strcmp(cmd, "slice") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        const char *name = pos(l, 4);
        int rect = num(l, 5, &ok), left = num(l, 6, &ok), right = num(l, 7, &ok);
        ok = ok && name &&
             kit_three_slice(c, s->clip, r, name, rect, opt_int(l, "palette", 0), left, right, flag(l, "vertical"),
                             paint_of(l)) == 0;
    } else if (strcmp(cmd, "face") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int id = num(l, 4, &ok);
        ok = ok && kit_face(c, s->clip, r, id, flag(l, "flip"), flag(l, "center") ? KIT_FACE_CENTER : KIT_FACE_BOTTOM,
                            paint_of(l)) == 0;
    } else if (strcmp(cmd, "itemrow") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int id = num(l, 4, &ok);
        KitTextStyle st = kit_text_style(opt_int(l, "ink", 0), KIT_LEFT);
        if (ok)
            kit_item_row(c, s->clip, r, id, &st);
    } else if (strcmp(cmd, "item") == 0 || strcmp(cmd, "unit") == 0 || strcmp(cmd, "status") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int id = num(l, 2, &ok);
        if (ok)
            ok = (cmd[0] == 'i'   ? kit_item_icon(c, s->clip, x, y, id, paint_of(l))
                  : cmd[0] == 'u' ? kit_unit_picture(c, s->clip, x, y, id, s->tick, paint_of(l))
                                  : kit_status_icon(c, s->clip, x, y, id, paint_of(l))) == 0;
    } else if (strcmp(cmd, "button") == 0) {
        UiDevice device;
        UiPadLayout pad;
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int g = glyph_of(pos(l, 2));
        ok = ok && g >= 0 && device_of(l, &device, &pad) == 0;
        if (ok)
            kit_button(c, s->clip, x, y, (UiGlyph)g, device, pad);
    } else if (strcmp(cmd, "number") == 0) {
        static const char *const families[] = {"large", "medium", "small", "party", "battle", "save"};
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int family = choose(pos(l, 2), families, KIT_DIGITS_COUNT, -1), value = num(l, 3, &ok);
        KitNumber n = {opt_int(l, "digits", 0), flag(l, "zero"), align_of(l, KIT_LEFT), opt_int(l, "spacing", 0),
                       opt_int(l, "palette", 0), paint_of(l)};
        ok = ok && family >= 0;
        if (ok)
            ok = kit_number(c, s->clip, x, y, (KitDigits)family, value, &n) > 0;
    } else if (strcmp(cmd, "gauge") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int value = num(l, 4, &ok), max = num(l, 5, &ok);
        unsigned int fill = color(pos(l, 6), &ok), track = color(pos(l, 7), &ok);
        if (ok)
            kit_gauge(c, s->clip, r, value, max, fill, track);
    } else if (strcmp(cmd, "gaugeart") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int w = num(l, 2, &ok), percent = num(l, 3, &ok);
        if (ok)
            kit_gauge_art(c, s->clip, x, y, w, percent);
    } else if (strcmp(cmd, "forecast") == 0 || strcmp(cmd, "vgauge") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int percent = num(l, 2, &ok);
        if (ok && cmd[0] == 'f')
            kit_forecast_bar(c, s->clip, x, y, percent);
        else if (ok)
            kit_vertical_gauge(c, s->clip, x, y, percent, opt_int(l, "palette", 0));
    } else if (strcmp(cmd, "scrollbar") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        int h = num(l, 2, &ok), visible = num(l, 3, &ok), total = num(l, 4, &ok), position = num(l, 5, &ok);
        if (ok)
            kit_scrollbar(c, s->clip, x, y, h, visible, total, position, opt_int(l, "track", 0x2e),
                          opt_int(l, "thumb", 0x2f));
    } else if (strcmp(cmd, "cursor") == 0 || strcmp(cmd, "indicator") == 0 || strcmp(cmd, "arrow") == 0 ||
               strcmp(cmd, "pagearrow") == 0 || strcmp(cmd, "more") == 0) {
        x = at(s->ox, num(l, 0, &ok)), y = at(s->oy, num(l, 1, &ok));
        if (!ok)
            ;
        else if (cmd[0] == 'c' && flag(l, "grid"))
            kit_grid_cursor(c, s->clip, x, y, s->tick);
        else if (cmd[0] == 'c')
            kit_sword_cursor(c, s->clip, x, y, s->tick);
        else if (cmd[0] == 'i')
            kit_choice_indicator(c, s->clip, at(x, 12), at(y, -4), flag(l, "selected"), flag(l, "disabled"),
                                 opt_int(l, "palette", -1));
        else if (cmd[0] == 'a')
            kit_scroll_arrow(c, s->clip, x, y, flag(l, "down"));
        else if (cmd[0] == 'p')
            kit_page_arrow(c, s->clip, x, y, flag(l, "left"));
        else
            kit_more_marker_at(c, s->clip, x, y, s->tick);
    } else if (strcmp(cmd, "tabs") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        int selected = num(l, 4, &ok), n = 0;
        const char *labels[MAX_TOKENS];
        for (int k = 1; k < l->count; k++)
            if (l->quoted[k])
                labels[n++] = l->word[k];
        if (ok)
            kit_text_tabs(c, s->clip, r, labels, n, selected, NULL);
    } else if (strcmp(cmd, "label") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_label_value(c, s->clip, r, pos(l, 4), pos(l, 5), opt_int(l, "ink", 0), opt_int(l, "valueink", 12));
    } else if (strcmp(cmd, "strip") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        KitStatus st = kit_status_default();
        st.title = pos(l, 4);
        st.title_message = opt_int(l, "message", 0);
        st.gil = opt_int(l, "gil", -1);
        st.title_ink = opt_int(l, "ink", st.title_ink), st.value_ink = opt_int(l, "valueink", st.value_ink);
        if (ok)
            kit_status_strip(c, s->clip, r, &st);
    } else if (strcmp(cmd, "softextend") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        if (ok)
            kit_extend_soft(c, s->clip, r, flag(l, "around") ? KIT_SOFT_AROUND : KIT_SOFT_SIDES);
    } else if (strcmp(cmd, "dialogue") == 0) {
        UiRect r = rect4(s, l, 0, &ok);
        KitDialogue d = kit_dialogue_default();
        d.face = opt_int(l, "face", 0), d.face_right = flag(l, "right"), d.face_flip = flag(l, "flip");
        d.reveal = opt_int(l, "reveal", -1), d.page = opt_int(l, "page", 0), d.more = flag(l, "more");
        d.width = opt_int(l, "width", 0), d.ink = opt_int(l, "ink", d.ink), d.tick = s->tick;
        if (ok && sourced)
            kit_dialogue(c, s->clip, r, source, source_length, &d);
        else if (ok)
            kit_dialogue_markup(c, s->clip, r, pos(l, 4), &d);
    } else {
        return -1;
    }
    return ok ? result : -1;
}

int kit_scene_draw(Canvas *c, UiRect clip, const char *source, unsigned int tick, char *error, int error_size)
{
    if (!c || !source)
        return -1;
    Scene *s = calloc(1, sizeof *s);
    if (!s)
        return -1;
    s->c = c, s->clip = s->base_clip = clip, s->tick = tick;
    if (error_size <= 0)
        error = NULL; /* no room: a negative size would pass snprintf a huge one */
    if (error)
        error[0] = 0;
    const KitTheme *theme_before = kit_theme_current();
    int number = 0;
    for (const char *p = source; *p;) {
        const char *end = strchr(p, '\n');
        size_t n = end ? (size_t)(end - p) : strlen(p);
        char text[LINE], raw[LINE];
        number++;
        if (n < sizeof text) {
            memcpy(text, p, n), text[n] = 0;
            memcpy(raw, text, n + 1);
            Line l;
            memset(&l, 0, sizeof l);
            split(text, &l);
            if (l.count > 0 && command(s, &l, raw) != 0) {
                if (s->failed++ == 0 && error)
                    snprintf(error, (size_t)error_size, "line %d: %.200s", number, raw);
            }
        } else if (s->failed++ == 0 && error) {
            snprintf(error, (size_t)error_size, "line %d: too long", number);
        }
        p += n + (end ? 1 : 0);
    }
    if (s->block != NONE && flush(s) != 0 && s->failed++ == 0 && error)
        snprintf(error, (size_t)error_size, "last block failed to draw");
    int failed = s->failed;
    free(s);
    kit_theme_set(theme_before); /* a scene's "theme" lasts for that scene */
    return failed;
}

int kit_scene_draw_file(Canvas *c, UiRect clip, const char *path, unsigned int tick, char *error, int error_size)
{
    FILE *f = path ? fopen(path, "rb") : NULL;
    if (!f)
        return -1;
    char *text = NULL;
    long size = 0;
    if (fseek(f, 0, SEEK_END) == 0 && (size = ftell(f)) >= 0 && fseek(f, 0, SEEK_SET) == 0 &&
        (text = malloc((size_t)size + 1)) != NULL)
        text[fread(text, 1, (size_t)size, f)] = 0;
    fclose(f);
    if (!text)
        return -1;
    int r = kit_scene_draw(c, clip, text, tick, error, error_size);
    free(text);
    return r;
}
