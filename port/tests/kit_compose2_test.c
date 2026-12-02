/* kit_compose2_test ROM: the scene format's battle map and effect pictures
 * (image maptex, efxtex, efxsprite, efxoam, efxbg) and its game text
 * sources (event=, book= on text, textbox, messagebox, dialogue), under
 * AddressSanitizer and UBSan. Each against the direct C call drawn the same
 * way (pixel-identical, and not blank); bad arguments fail the line and
 * draw nothing; the clip holds; the decoded pictures are kept (a repeated
 * draw decodes nothing and allocates nothing) and bounded (thousands of
 * distinct pictures stay within the cache's bytes); another kit_open empties
 * the cache and the same scene draws the same again. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sanitizer/allocator_interface.h>

#include "kit.h"
#include "kit_draw.h"
#include "kit_efx.h"
#include "kit_event_text.h"
#include "kit_map.h"
#include "kit_scene.h"
#include "kit_screen.h"
#include "kit_text.h"
#include "kit_widgets.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 40) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static Canvas a, b;
static const unsigned int SENT = 0x5a3c96e1u;
static const char *const TITLE = "effect/common/c_all_title.efx";

static int same(void)
{
    return memcmp(&a, &b, sizeof a) == 0;
}

/* Pixels of C that are not VALUE, inside R (INSIDE 1) or outside it. */
static long count(const Canvas *c, UiRect r, int inside, unsigned int value)
{
    long n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            int in = x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
            n += in == inside && c->px[y][x] != value;
        }
    return n;
}

static int draw(Canvas *c, UiRect clip, const char *scene, unsigned int tick)
{
    char err[256];
    int r = kit_scene_draw(c, clip, scene, tick, err, sizeof err);
    if (r != 0)
        printf("  scene failed %d line(s): %s\n", r, err);
    return r;
}

/* LINE drawn by the scene, against IMG at X, Y drawn by kit_image. */
static void against(const char *line, const KitBitmap *img, int x, int y, const char *what)
{
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    int r = draw(&a, KIT_ALL, line, 0);
    kit_image(&b, KIT_ALL, x, y, &img->img, kit_paint());
    CHECK(r == 0 && img->px && same() && count(&a, KIT_ALL, 1, 0) > 0, "%s: \"%s\" is the direct call's pixels", what, line);
}

/* --------------------------------------------------------- pictures */

static int title, oam_file, bg_file, map_rec, map_tex, map_variants;
/* a sprite logical frame whose first record is not its frame number */
static int multi_file = -1, multi_sprite, multi_frame, multi_first;

static void find_subjects(void)
{
    title = kit_efx_find(TITLE);
    oam_file = bg_file = -1;
    for (int f = 0; f < kit_efx_count() && (oam_file < 0 || bg_file < 0 || multi_file < 0); f++) {
        KitEfxInfo info;
        if (kit_efx_info(f, &info) != 0)
            continue;
        if (oam_file < 0 && info.oams > 0)
            oam_file = f;
        if (bg_file < 0 && info.bg3s > 0)
            bg_file = f;
        for (int i = 0; i < info.sprites && multi_file < 0; i++) {
            KitEfxSprite sp;
            if (kit_efx_sprite(f, i, &sp) != 0)
                continue;
            for (int fr = 1; fr < sp.logical_frames && multi_file < 0; fr++) {
                int first = -1;
                if (kit_efx_sprite_frame(f, i, fr, &first, NULL) >= 0 && first != fr)
                    multi_file = f, multi_sprite = i, multi_frame = fr, multi_first = first;
            }
        }
    }
    CHECK(multi_file >= 0, "a sprite frame that is not its record number");
    /* a record with more than one palette variant */
    map_rec = map_tex = -1, map_variants = 0;
    for (int r = 0; r < kit_map_count() && map_rec < 0; r++) {
        KitMapRecord rec;
        if (kit_map_record(r, &rec) == 0 && rec.variants > 1 && rec.textures > 0)
            map_rec = r, map_tex = rec.textures - 1, map_variants = rec.variants;
    }
    CHECK(title >= 0 && oam_file >= 0 && bg_file >= 0 && map_rec >= 0, "subjects: title %d, OAM %d, BG3 %d, map %d", title,
          oam_file, bg_file, map_rec);
}

static void test_pictures(void)
{
    char line[256];
    KitBitmap img;
    /* maptex: every variant, and no VARIANT is variant 0 */
    for (int v = 0; v < map_variants; v++) {
        CHECK(kit_map_texture(map_rec, map_tex, v, &img) == 0, "kit_map_texture %d %d %d", map_rec, map_tex, v);
        snprintf(line, sizeof line, "image 30 -10 maptex %d %d %d", map_rec, map_tex, v);
        against(line, &img, 30, -10, "maptex");
        if (v == 0) {
            snprintf(line, sizeof line, "image 30 -10 maptex %d %d", map_rec, map_tex);
            against(line, &img, 30, -10, "maptex, no variant");
        }
        kit_bitmap_free(&img);
    }
    /* maptex filling a box by a mode: kit_backdrop's pixels */
    CHECK(kit_map_texture(map_rec, map_tex, 1, &img) == 0, "kit_map_texture");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    snprintf(line, sizeof line, "origin 10 20\nimage 5 5 maptex %d %d 1 w=300 h=200 mode=contain at=topleft", map_rec, map_tex);
    int r = draw(&a, KIT_ALL, line, 0);
    kit_backdrop(&b, KIT_ALL, (UiRect){15, 25, 300, 200}, &img.img, KIT_BACKDROP_CONTAIN, KIT_AT_TOP_LEFT, kit_paint());
    CHECK(r == 0 && same() && count(&a, KIT_ALL, 1, 0) > 0, "maptex w= h= mode=contain is kit_backdrop");
    kit_bitmap_free(&img);

    /* efxtex: every title texture, by index and by path */
    KitEfxInfo info;
    kit_efx_info(title, &info);
    CHECK(info.textures == 10, "the title file has %d textures", info.textures);
    for (int i = 0; i < info.textures; i++) {
        CHECK(kit_efx_texture_image(title, i, &img) == 0, "texture %d", i);
        snprintf(line, sizeof line, "image 100 50 efxtex %d %d", title, i);
        against(line, &img, 100, 50, "efxtex by index");
        snprintf(line, sizeof line, "image 100 50 efxtex \"%s\" %d alpha=255", TITLE, i);
        against(line, &img, 100, 50, "efxtex by path");
        kit_bitmap_free(&img);
    }
    /* efxsprite: each title sprite's frame 0 is its first record's picture */
    for (int i = 0; i < info.sprites; i++) {
        int first = -1, n = 0;
        CHECK(kit_efx_sprite_frame(title, i, 0, &first, &n) >= 0 && kit_efx_sprite_image(title, i, first, &img) == 0,
              "sprite %d frame 0", i);
        snprintf(line, sizeof line, "image 7 9 efxsprite \"%s\" %d 0", TITLE, i);
        against(line, &img, 7, 9, "efxsprite");
        kit_bitmap_free(&img);
    }
    /* FRAME is a logical frame, not a record */
    CHECK(kit_efx_sprite_image(multi_file, multi_sprite, multi_first, &img) == 0, "sprite record %d", multi_first);
    snprintf(line, sizeof line, "image 7 9 efxsprite %d %d %d", multi_file, multi_sprite, multi_frame);
    against(line, &img, 7, 9, "efxsprite, a frame of several records");
    kit_bitmap_free(&img);
    /* efxoam: frame 0 of the first file with OAM sprites */
    CHECK(kit_efx_oam_image(oam_file, 0, 0, -1, &img, NULL, NULL) == 0, "OAM image");
    snprintf(line, sizeof line, "image 200 100 efxoam %d 0 0", oam_file);
    against(line, &img, 200, 100, "efxoam");
    kit_bitmap_free(&img);
    /* efxbg */
    CHECK(kit_efx_bg3_image(bg_file, 0, &img) == 0, "BG3 image");
    snprintf(line, sizeof line, "image -20 40 efxbg %d 0", bg_file);
    against(line, &img, -20, 40, "efxbg");
    kit_bitmap_free(&img);
}

/* ------------------------------------------------------------- text */

static int ev_file = -1, ev_index = -1, bk_entry = -1;

/* An event message and a quest briefing whose German bytes differ from
 * their English ones, so a scene that ignores the kit's language shows. */
static void find_text(void)
{
    for (int f = 0; f < kit_event_file_count(KIT_DE) && ev_file < 0; f++)
        for (int i = 0; i < kit_event_message_count(KIT_DE, f) && ev_file < 0; i++) {
            int nd = 0, nu = 0;
            const unsigned char *d = kit_event_message(KIT_DE, f, i, &nd), *u = kit_event_message(KIT_US, f, i, &nu);
            if (d && u && nd > 40 && (nd != nu || memcmp(d, u, (size_t)nd) != 0))
                ev_file = f, ev_index = i;
        }
    static unsigned char d[4096], u[4096];
    for (int e = 0; e < kit_book_entry_count(KIT_BOOK_QUEST, KIT_DE) && bk_entry < 0; e++) {
        int nd = kit_book_message(KIT_BOOK_QUEST, KIT_DE, e, 0, d, sizeof d);
        int nu = kit_book_message(KIT_BOOK_QUEST, KIT_US, e, 0, u, sizeof u);
        if (nd > 40 && nu > 0 && (nd != nu || memcmp(d, u, (size_t)nd) != 0))
            bk_entry = e;
    }
    CHECK(ev_file >= 0 && bk_entry >= 0, "text subjects: event %d:%d, quest %d", ev_file, ev_index, bk_entry);
}

/* The four commands with OPTION, against the direct calls over TEXT
 * (LENGTH bytes to draw). */
static void text_commands(const char *option, const unsigned char *text, int length, const char *what)
{
    char line[256];
    UiRect r = {20, 30, 420, 200};
    unsigned int tick = 5;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    snprintf(line, sizeof line, "text 20 30 420 200 %s wrap", option);
    int rc = draw(&a, KIT_ALL, line, tick);
    KitTextStyle st = kit_text_style(0, KIT_LEFT);
    st.wrap = 1, st.tick = tick;
    kit_text_draw(&b, KIT_ALL, r, text, length, &st);
    CHECK(rc == 0 && same() && count(&a, KIT_ALL, 1, 0) > 0, "%s: text is kit_text_draw", what);

    canvas_clear(&a, 0), canvas_clear(&b, 0);
    snprintf(line, sizeof line, "textbox 20 30 420 200 %s", option);
    rc = draw(&a, KIT_ALL, line, tick);
    KitBox box = kit_box_default();
    box.tick = tick;
    kit_text_box_in(&b, KIT_ALL, r, text, length, &box);
    CHECK(rc == 0 && same() && count(&a, KIT_ALL, 1, 0) > 0, "%s: textbox is kit_text_box_in", what);

    canvas_clear(&a, 0), canvas_clear(&b, 0);
    snprintf(line, sizeof line, "messagebox 0 0 640 360 %s placement=2 face=12", option);
    rc = draw(&a, KIT_ALL, line, tick);
    KitMessage m = {2, 12, 0, -1, 0, 0, tick, -1, 0};
    kit_message_window(&b, KIT_ALL, KIT_ALL, text, length, &m);
    CHECK(rc == 0 && same() && count(&a, KIT_ALL, 1, 0) > 0, "%s: messagebox is kit_message_window", what);

    canvas_clear(&a, 0), canvas_clear(&b, 0);
    snprintf(line, sizeof line, "dialogue 0 0 640 360 %s face=12 right", option);
    rc = draw(&a, KIT_ALL, line, tick);
    KitDialogue d = kit_dialogue_default();
    d.face = 12, d.face_right = 1, d.tick = tick;
    kit_dialogue(&b, KIT_ALL, KIT_ALL, text, length, &d);
    CHECK(rc == 0 && same() && count(&a, KIT_ALL, 1, 0) > 0, "%s: dialogue is kit_dialogue", what);
}

static void test_text(void)
{
    char option[64];
    static unsigned char book[4096];
    for (int lang = KIT_DE; lang >= KIT_US; lang -= KIT_DE - KIT_US) {
        kit_set_language(lang);
        int n = 0;
        const unsigned char *t = kit_event_message(lang, ev_file, ev_index, &n);
        snprintf(option, sizeof option, "event=%d:%d", ev_file, ev_index);
        CHECK(t != NULL, "event message");
        if (t)
            text_commands(option, t, n + 1, lang == KIT_DE ? "event (de)" : "event (us)");
        n = kit_book_message(KIT_BOOK_QUEST, lang, bk_entry, 0, book, sizeof book);
        snprintf(option, sizeof option, "book=quest:%d:0", bk_entry);
        CHECK(n > 0, "quest message");
        if (n > 0)
            text_commands(option, book, n + 1, lang == KIT_DE ? "book (de)" : "book (us)");
    }
    /* the other two books and hex numbers */
    kit_set_language(KIT_US);
    for (int k = KIT_BOOK_RUMOR; k <= KIT_BOOK_NOTICE; k++) {
        int n = kit_book_message((KitBook)k, KIT_US, 0, 0, book, sizeof book);
        snprintf(option, sizeof option, "book=%s:0x0:0", k == KIT_BOOK_RUMOR ? "rumor" : "notice");
        CHECK(n > 0, "book %d message", k);
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        char line[128];
        snprintf(line, sizeof line, "text 0 0 640 360 %s wrap", option);
        int rc = draw(&a, KIT_ALL, line, 0);
        KitTextStyle st = kit_text_style(0, KIT_LEFT);
        st.wrap = 1;
        kit_text_draw(&b, KIT_ALL, KIT_ALL, book, n + 1, &st);
        CHECK(rc == 0 && n > 0 && same() && count(&a, KIT_ALL, 1, 0) > 0, "%s is kit_book_message's text", option);
    }
}

/* ---------------------------------------------------- bad arguments */

static void test_bad(void)
{
    char scene[4096];
    int n = snprintf(scene, sizeof scene,
                     "image 0 0 maptex 99999 0\n"
                     "image 0 0 maptex %d 999\n"
                     "image 0 0 maptex %d %d 99\n"
                     "image 0 0 maptex %d %d -1\n"
                     "image 0 0 maptex %d\n"
                     "image 0 0 maptex x 0\n"
                     "image 0 0 efxtex 99999 0\n"
                     "image 0 0 efxtex -1 0\n"
                     "image 0 0 efxtex \"effect/common/none.efx\" 0\n"
                     "image 0 0 efxtex \"%s\" 10\n"
                     "image 0 0 efxtex \"%s\"\n"
                     "image 0 0 efxtex 2147483647 2147483647\n"
                     "image 0 0 efxsprite \"%s\" 0\n"
                     "image 0 0 efxsprite \"%s\" 0 1\n"
                     "image 0 0 efxsprite \"%s\" 99 0\n"
                     "image 0 0 efxoam %d 0\n"
                     "image 0 0 efxoam %d 999 0\n"
                     "image 0 0 efxoam %d 0 999\n"
                     "image 0 0 efxbg %d 999\n"
                     "image 0 0 efxbg %d\n"
                     "text 0 0 200 16 event=0:99999\n"
                     "text 0 0 200 16 event=99999:0\n"
                     "text 0 0 200 16 event=%d\n"
                     "text 0 0 200 16 event=%d:%d:0\n"
                     "text 0 0 200 16 event=a:b\n"
                     "text 0 0 200 16 event=%d:\n"
                     "text 0 0 200 16 event=:%d\n"
                     "text 0 0 200 16 event=99999999999:0\n"
                     "text 0 0 200 16 \"markup too\" event=%d:%d\n"
                     "textbox 0 0 200 64 book=quest:%d\n"
                     "textbox 0 0 200 64 book=nope:0:0\n"
                     "textbox 0 0 200 64 book=quest:99999:0\n"
                     "textbox 0 0 200 64 book=quest:%d:99\n"
                     "textbox 0 0 200 64 book=:0:0\n"
                     "messagebox 0 0 640 360 book=quest:%d:0 event=%d:%d\n"
                     "dialogue 0 0 640 360 book=rumor:-1:0\n"
                     "dialogue 0 0 640 360 event=\n",
                     map_rec, map_rec, map_tex, map_rec, map_tex, map_rec, TITLE, TITLE, TITLE, TITLE, TITLE, oam_file,
                     oam_file, oam_file, bg_file, bg_file, ev_file, ev_file, ev_index, ev_file, ev_index, ev_file,
                     ev_index, bk_entry, bk_entry, bk_entry, ev_file, ev_index);
    int lines = 0;
    for (int i = 0; i < n; i++)
        lines += scene[i] == '\n';
    canvas_clear(&a, SENT);
    int failed = kit_scene_draw(&a, KIT_ALL, scene, 0, NULL, 0);
    CHECK(failed == lines, "%d of %d bad lines fail", failed, lines);
    CHECK(count(&a, KIT_ALL, 1, SENT) == 0, "and draw nothing");
    /* each line alone, so one that does not fail shows */
    for (char *p = scene, *e; *p; p = e + 1) {
        e = strchr(p, '\n');
        *e = 0;
        CHECK(kit_scene_draw(&a, KIT_ALL, p, 0, NULL, 0) == 1, "fails: %s", p);
    }
}

/* ------------------------------------------------------------- clip */

static void test_clip(void)
{
    char scene[1024];
    UiRect clip = {50, 50, 100, 100};
    snprintf(scene, sizeof scene,
             "image -60 -40 maptex %d %d 1\n"
             "image 40 40 efxtex \"%s\" 4 w=900 h=900 mode=tile\n"
             "image 120 120 efxsprite \"%s\" 8 0\n"
             "image 130 30 efxoam %d 0 0\n"
             "image 30 130 efxbg %d 0\n"
             "text 0 0 640 360 event=%d:%d wrap\n"
             "textbox 30 30 300 300 book=quest:%d:0\n"
             "messagebox 0 0 640 360 event=%d:%d\n"
             "dialogue -100 -100 900 600 book=quest:%d:0 face=12\n",
             map_rec, map_tex, TITLE, TITLE, oam_file, bg_file, ev_file, ev_index, bk_entry, ev_file, ev_index, bk_entry);
    canvas_clear(&a, SENT);
    int r = kit_scene_draw(&a, clip, scene, 0, NULL, 0);
    CHECK(r == 0, "the clipped scene draws (%d failed)", r);
    CHECK(count(&a, clip, 0, SENT) == 0, "nothing outside the clip");
    CHECK(count(&a, clip, 1, SENT) > 1000, "and something inside it");
}

/* ------------------------------------------------------------ cache */

static void test_cache(void)
{
    char line[256];
    int pictures;
    long bytes;
    unsigned long d0, d1;
    snprintf(line, sizeof line,
             "image 0 0 maptex %d %d 1\nimage 0 0 efxtex \"%s\" 4\nimage 0 0 efxsprite \"%s\" 8 0\n"
             "image 0 0 efxoam %d 0 0\nimage 0 0 efxbg %d 0\n",
             map_rec, map_tex, TITLE, TITLE, oam_file, bg_file);
    draw(&a, KIT_ALL, line, 0);
    kit_scene_cache_info(&pictures, &bytes, &d0);
    size_t m0 = __sanitizer_get_current_allocated_bytes();
    for (int i = 0; i < 50; i++)
        draw(&a, KIT_ALL, line, (unsigned int)i);
    size_t m1 = __sanitizer_get_current_allocated_bytes();
    kit_scene_cache_info(&pictures, &bytes, &d1);
    CHECK(d1 == d0, "50 redraws of five pictures decode nothing (%lu decodes)", d1 - d0);
    CHECK(m1 == m0, "and allocate nothing (%ld bytes)", (long)(m1 - m0));
    CHECK(pictures >= 5 && bytes > 0, "the five are kept (%d pictures, %ld bytes)", pictures, bytes);

    /* every effect texture of every file: far more than the cache holds */
    long total = 0;
    int distinct = 0;
    size_t before = __sanitizer_get_current_allocated_bytes();
    for (int f = 0; f < kit_efx_count(); f++) {
        KitEfxInfo info;
        if (kit_efx_info(f, &info) != 0)
            continue;
        for (int i = 0; i < info.textures; i++) {
            KitEfxTexture t;
            if (kit_efx_texture(f, i, &t) == 0)
                total += 4L * t.width * t.height;
            snprintf(line, sizeof line, "image 0 0 efxtex %d %d", f, i);
            distinct += kit_scene_draw(&a, KIT_ALL, line, 0, NULL, 0) == 0;
        }
    }
    size_t after = __sanitizer_get_current_allocated_bytes();
    kit_scene_cache_info(&pictures, &bytes, NULL);
    printf("  %d distinct textures (%ld bytes decoded); the cache holds %d (%ld bytes); heap %+ld bytes\n", distinct,
           total, pictures, bytes, (long)after - (long)before);
    CHECK(distinct > 1000 && total > 4L * KIT_SCENE_CACHE_BYTES, "the sweep decodes past the cache's size");
    CHECK(pictures <= KIT_SCENE_CACHE_PICTURES && bytes <= KIT_SCENE_CACHE_BYTES, "the cache stays in its bounds");
    CHECK((long)after - (long)before <= (long)KIT_SCENE_CACHE_BYTES + (1L << 20), "the heap grew %ld bytes",
          (long)after - (long)before);
    /* the least recently drawn went first: the first five decode again */
    kit_scene_cache_info(NULL, NULL, &d0);
    snprintf(line, sizeof line, "image 0 0 efxsprite \"%s\" 8 0\n", TITLE);
    draw(&a, KIT_ALL, line, 0);
    kit_scene_cache_info(NULL, NULL, &d1);
    CHECK(d1 == d0 + 1, "an evicted picture decodes again");
}

/* ------------------------------------------------------- a second open */

static void test_reopen(const char *rom)
{
    char scene[512];
    snprintf(scene, sizeof scene,
             "image 0 0 maptex %d %d 1\nimage 300 0 efxtex \"%s\" 1\nimage 300 80 efxsprite \"%s\" 8 0\n"
             "image 0 200 efxoam %d 0 0\nimage 384 100 efxbg %d 0\ntext 0 300 640 60 event=%d:%d wrap\n",
             map_rec, map_tex, TITLE, TITLE, oam_file, bg_file, ev_file, ev_index);
    int lines = 6;
    canvas_clear(&a, 0);
    CHECK(draw(&a, KIT_ALL, scene, 0) == 0, "the scene draws");
    static const unsigned char junk[1024];
    CHECK(kit_open_memory(junk, sizeof junk) != 0, "a bad open fails");
    int pictures = -1;
    kit_scene_cache_info(&pictures, NULL, NULL);
    CHECK(pictures == 0, "and empties the cache (%d left)", pictures);
    canvas_clear(&b, SENT);
    CHECK(kit_scene_draw(&b, KIT_ALL, scene, 0, NULL, 0) == lines, "with no ROM every line fails");
    CHECK(count(&b, KIT_ALL, 1, SENT) == 0, "and draws nothing");
    CHECK(kit_open(rom) == 0, "reopen");
    unsigned long d0, d1;
    kit_scene_cache_info(NULL, NULL, &d0);
    canvas_clear(&b, 0);
    CHECK(draw(&b, KIT_ALL, scene, 0) == 0 && same(), "after a second open the same pixels");
    kit_scene_cache_info(&pictures, NULL, &d1);
    CHECK(d1 == d0 + 5 && pictures == 5, "decoded again from the new image (%lu decodes, %d kept)", d1 - d0, pictures);
}

int main(int argc, char **argv)
{
    if (argc < 2 || kit_open(argv[1]) != 0) {
        printf("no ROM, skipped\nkit_compose2_test: 0 checks, 0 failures\n");
        return 0;
    }
    find_subjects();
    find_text();
    if (failures == 0) {
        test_pictures();
        test_text();
        test_bad();
        test_clip();
        test_cache();
        test_reopen(argv[1]);
    }
    printf("kit_compose2_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
