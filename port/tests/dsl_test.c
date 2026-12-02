/* The DSL layout reader (port/ui/dsl.c) against tools/native/dsl_oracle.py:
 * shop_menu's texture names, layouts 2, 3, 5 and 0x19 field by field, and
 * image elements drawn pixel for pixel (headers, tabs, stretched and
 * mirrored frame pieces, an untextured bar); clipping; the palette and
 * rectangle accessors of art.c; bad arguments; every truncation and a
 * byte-flip fuzz of the file under ASan. Then the shop view (view_shop.c,
 * linked with stubs for the game, text and widgets): its tab and header
 * art equal dsl_draw_image's, and a click on a tab steers the game's
 * category there with Left/Right presses. Writes a preview canvas.
 *   dsl_test ORACLE_DIR ROM PREVIEW.png */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "canvas.h"
#include "ram.h"
#include "textwin.h"
#include "dsl.h"
#include "font.h"
#include "input.h"
#include "read_shop.h"
#include "romfs.h"
#include "text.h"
#include "view.h"
#include "widgets.h"

static int failures, checks;
#define CHECK(cond) do { checks++; if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

static char dir[512];
static Canvas canvas;

static unsigned char *load(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc(n + 1);
    if (!buf || fread(buf, 1, n, f) != (size_t)n) {
        free(buf);
        fclose(f);
        return NULL;
    }
    buf[n] = 0;
    fclose(f);
    *size = (unsigned int)n;
    return buf;
}

static const Dsl *shop;

/* ------------------------------------------------------- the oracle */

static void check_element(const char *line)
{
    char name[64];
    int lid, pos, v[25], n = 0;
    if (sscanf(line, "el %63s %d %d %n", name, &lid, &pos, &n) != 3) {
        printf("FAIL bad oracle line %s", line);
        failures++;
        return;
    }
    const char *p = line + n;
    for (int i = 0; i < 25; i++) {
        int k = 0;
        if (sscanf(p, "%d%n", &v[i], &k) != 1) {
            printf("FAIL bad oracle line %s", line);
            failures++;
            return;
        }
        p += k;
    }
    const DslElement *e = dsl_element(shop, lid, pos);
    checks++;
    if (!e) {
        printf("FAIL layout 0x%x element %d missing\n", lid, pos);
        failures++;
        return;
    }
    int got[25] = {e->id, e->parent, e->index, e->kind, e->flags, e->x, e->y, e->w, e->h,
                   e->match_count, e->number_mode, e->digit_rect_base, e->span,
                   e->color1, e->color2, e->palette, e->draw_flags, e->texture, e->rect, e->opacity,
                   e->cell_layout, e->rows, e->cols, e->track_color, e->thumb_color};
    static const char *const fields[25] = {
        "id", "parent", "index", "kind", "flags", "x", "y", "w", "h", "match_count", "number_mode",
        "digit_rect_base", "span", "color1", "color2", "palette", "draw_flags", "texture", "rect",
        "opacity", "cell_layout", "rows", "cols", "track_color", "thumb_color"};
    for (int i = 0; i < 25; i++)
        if (got[i] != v[i]) {
            printf("FAIL layout 0x%x element %d %s: %d, expected %d\n", lid, pos, fields[i], got[i], v[i]);
            failures++;
            return;
        }
    const DslElement *f = dsl_find(shop, lid, e->id);
    CHECK(f && f->index <= e->index);
}

/* Draw the element alone at (X0, Y0) on a clear canvas: the rect equals the
 * oracle's pixels, and nothing outside it is written. */
static void check_pixels(const char *line)
{
    char name[64], file[128], path[700];
    int lid, eid, w, h;
    if (sscanf(line, "pix %63s %d %d %d %d %127s", name, &lid, &eid, &w, &h, file) != 6) {
        printf("FAIL bad oracle line %s", line);
        failures++;
        return;
    }
    snprintf(path, sizeof path, "%s/%s", dir, file);
    unsigned int n;
    unsigned char *d = load(path, &n);
    const DslElement *e = dsl_find(shop, lid, eid);
    checks++;
    if (!d || n != (unsigned int)(w * h * 4) || !e) {
        printf("FAIL layout 0x%x id 0x%x: oracle %s or element missing\n", lid, eid, path);
        failures++;
        free(d);
        return;
    }
    const int x0 = 300 - w / 2, y0 = 100;
    canvas_clear(&canvas, 0);
    int r = dsl_draw_image(&canvas, (UiRect){0, 0, UI_W, UI_H}, x0, y0, shop, e);
    int bad = 0, first = -1, outside = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int got = canvas.px[y][x];
            if (x >= x0 && y >= y0 && x < x0 + w && y < y0 + h) {
                int i = (y - y0) * w + (x - x0);
                unsigned int want = d[4 * i] | d[4 * i + 1] << 8 | d[4 * i + 2] << 16 | (unsigned int)d[4 * i + 3] << 24;
                if (got != want) {
                    if (first < 0)
                        first = i;
                    bad++;
                }
            } else if (got) {
                outside++;
            }
        }
    if (r != 0 || bad || outside) {
        printf("FAIL layout 0x%x id 0x%x: draw %d, %d of %d pixels differ", lid, eid, r, bad, w * h);
        if (first >= 0) {
            int i = first;
            unsigned int want = d[4 * i] | d[4 * i + 1] << 8 | d[4 * i + 2] << 16 | (unsigned int)d[4 * i + 3] << 24;
            printf(", first at %d,%d: %08x, expected %08x", i % w, i / w, canvas.px[y0 + i / w][x0 + i % w], want);
        }
        printf(", %d written outside\n", outside);
        failures++;
    }
    /* the opaque bounds agree with the oracle's alpha */
    int bx0 = w, by0 = h, bx1 = -1, by1 = -1;
    for (int i = 0; i < w * h; i++)
        if (d[4 * i + 3]) {
            int x = i % w, y = i / w;
            bx0 = x < bx0 ? x : bx0, by0 = y < by0 ? y : by0;
            bx1 = x > bx1 ? x : bx1, by1 = y > by1 ? y : by1;
        }
    UiRect b = dsl_image_bounds(shop, e);
    UiRect want = bx1 < 0 ? (UiRect){0, 0, 0, 0} : (UiRect){bx0, by0, bx1 - bx0 + 1, by1 - by0 + 1};
    checks++;
    if (b.x != want.x || b.y != want.y || b.w != want.w || b.h != want.h) {
        printf("FAIL layout 0x%x id 0x%x bounds %d,%d %dx%d, expected %d,%d %dx%d\n", lid, eid,
               b.x, b.y, b.w, b.h, want.x, want.y, want.w, want.h);
        failures++;
    }
    /* clipped to the right half and the top 5 rows: the rest stays clear,
     * what is inside is unchanged */
    UiRect clip = {x0 + w / 2, y0 - 10, UI_W, 15};
    canvas_clear(&canvas, 0);
    dsl_draw_image(&canvas, clip, x0, y0, shop, e);
    bad = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int got = canvas.px[y][x], want_px = 0;
            int in = x >= clip.x && y >= clip.y && x < clip.x + clip.w && y < clip.y + clip.h &&
                     x >= x0 && y >= y0 && x < x0 + w && y < y0 + h;
            if (in) {
                int i = (y - y0) * w + (x - x0);
                want_px = d[4 * i] | d[4 * i + 1] << 8 | d[4 * i + 2] << 16 | (unsigned int)d[4 * i + 3] << 24;
            }
            bad += got != want_px;
        }
    checks++;
    if (bad) {
        printf("FAIL layout 0x%x id 0x%x clipped: %d pixels wrong\n", lid, eid, bad);
        failures++;
    }
    free(d);
}

static void oracle(void)
{
    char path[700];
    unsigned int size;
    snprintf(path, sizeof path, "%s/dsl.txt", dir);
    char *text = (char *)load(path, &size);
    if (!text) {
        printf("FAIL no oracle %s\n", path);
        failures++;
        return;
    }
    int elements = 0, pixels = 0, layouts = 0;
    for (char *line = text, *next; line && *line; line = next) {
        next = strchr(line, '\n');
        if (next)
            *next++ = 0;
        char name[64], tex[64];
        int a, b, v[7];
        if (sscanf(line, "file %63s %d %d", name, &a, &b) == 3) {
            CHECK(dsl_layout_count(shop) == a);
            CHECK(dsl_texture_count(shop) == b);
        } else if (sscanf(line, "name %63s %d %63s", name, &a, tex) == 3) {
            const char *got = dsl_texture_name(shop, a);
            CHECK(got && strcmp(got, tex) == 0);
        } else if (sscanf(line, "layout %63s %d %d %d %d %d %d %d", name, &a, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) == 8) {
            const DslLayout *l = dsl_layout(shop, a);
            CHECK(l && l->id == a && l->table_index == v[0] && l->count == v[1] && l->origin_x == v[2] &&
                  l->origin_y == v[3] && l->width == v[4] && l->height == v[5]);
            if (l)
                CHECK(dsl_element(shop, a, l->count) == NULL);
            layouts++;
        } else if (strncmp(line, "el ", 3) == 0) {
            check_element(line);
            elements++;
        } else if (strncmp(line, "pix ", 4) == 0) {
            check_pixels(line);
            pixels++;
        }
    }
    printf("dsl: %d layouts, %d elements, %d images against the oracle\n", layouts, elements, pixels);
    CHECK(layouts == 4 && elements > 90 && pixels > 4);
    free(text);
}

/* ------------------------------------------------- arguments, the API */

static void api(void)
{
    const Dsl *d = (const Dsl *)&canvas;
    CHECK(dsl_open(NULL, &d) != 0 && d == NULL);
    d = (const Dsl *)&canvas;
    CHECK(dsl_open("", &d) != 0 && d == NULL);
    d = (const Dsl *)&canvas;
    CHECK(dsl_open("../shop_menu", &d) != 0 && d == NULL);
    d = (const Dsl *)&canvas;
    CHECK(dsl_open("no_such_layout", &d) != 0 && d == NULL);
    CHECK(dsl_open("shop_menu", NULL) != 0);
    const Dsl *again = NULL;
    CHECK(dsl_open("shop_menu", &again) == 0 && again == shop);   /* cached */

    CHECK(dsl_layout(NULL, 3) == NULL && dsl_element(NULL, 3, 0) == NULL && dsl_find(NULL, 3, 0x3b) == NULL);
    CHECK(dsl_layout(shop, 0x9999) == NULL);
    CHECK(dsl_element(shop, 3, -1) == NULL);
    CHECK(dsl_element(shop, 0x9999, 0) == NULL);
    CHECK(dsl_find(shop, 3, 0x9999) == NULL);
    const DslElement *item = dsl_find(shop, 3, 0x3b);
    CHECK(item && item->index == 15 && item->kind == DSL_IMAGE && dsl_element(shop, 3, 15) == item);
    CHECK(dsl_texture_name(shop, DSL_NO_TEXTURE) == NULL && dsl_texture_name(shop, -1) == NULL &&
          dsl_texture_name(shop, dsl_texture_count(shop)) == NULL && dsl_texture_name(NULL, 0) == NULL);
    CHECK(dsl_layout_count(NULL) == 0 && dsl_texture_count(NULL) == 0);

    canvas_clear(&canvas, 0);
    UiRect all = {0, 0, UI_W, UI_H};
    CHECK(dsl_draw_image(&canvas, all, 0, 0, shop, dsl_find(shop, 3, 0x37)) != 0);   /* a group */
    CHECK(dsl_draw_image(&canvas, all, 0, 0, shop, dsl_find(shop, 2, 0x26)) != 0);   /* text */
    CHECK(dsl_draw_image(&canvas, all, 0, 0, shop, NULL) != 0);
    CHECK(dsl_draw_image(&canvas, all, 0, 0, NULL, item) != 0);
    CHECK(dsl_draw_image(NULL, all, 0, 0, shop, item) != 0);
    /* far off the canvas, or with a reversed clip: nothing written */
    dsl_draw_image(&canvas, all, -5000, 40000, shop, item);
    dsl_draw_image(&canvas, (UiRect){100, 100, -50, -50}, 100, 100, shop, item);
    DslElement wide = *item;
    wide.w = 32767, wide.h = 32767;
    dsl_draw_image(&canvas, (UiRect){0, 0, 0, 0}, -100, -100, shop, &wide);
    int written = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            written += canvas.px[y][x] != 0;
    CHECK(written == 0);
    DslElement none = *item;
    none.w = 0;
    CHECK(dsl_draw_image(&canvas, all, 0, 0, shop, &none) != 0);
    UiRect b = dsl_image_bounds(shop, &none);
    CHECK(b.w == 0 && b.h == 0);

    /* art.c: palette banks and rectangles */
    UiImage plain, bank0, bank0b, bank4, junk = {7, 7, (const unsigned int *)&canvas};
    CHECK(art_ui_texture("shop_menu", &plain) == 0);
    CHECK(art_ui_texture_palette("shop_menu", 0, &bank0) == 0 && bank0.w == plain.w && bank0.h == plain.h &&
          memcmp(bank0.px, plain.px, (size_t)plain.w * plain.h * 4) == 0);
    CHECK(art_ui_texture_palette("shop_menu", 0, &bank0b) == 0 && bank0b.px == bank0.px);   /* cached */
    CHECK(art_ui_texture_palette("shop_menu", 4, &bank4) == 0 && bank4.w == plain.w &&
          memcmp(bank4.px, plain.px, (size_t)plain.w * plain.h * 4) != 0);
    /* shop_menu: 4bpp, 288 palette bytes = 9 banks of 0x20 */
    UiImage last;
    CHECK(art_ui_texture_palette("shop_menu", 8, &last) == 0);
    last = junk; CHECK(art_ui_texture_palette("shop_menu", 9, &last) != 0 && last.px == NULL && last.w == 0);
    last = junk; CHECK(art_ui_texture_palette("shop_menu", -1, &last) != 0 && last.px == NULL);
    last = junk; CHECK(art_ui_texture_palette(NULL, 0, &last) != 0 && last.px == NULL);
    last = junk; CHECK(art_ui_texture_palette("../shop_menu", 0, &last) != 0 && last.px == NULL);
    CHECK(art_ui_texture_palette("shop_menu", 0, NULL) != 0);
    UiRect r, r2;
    /* dsl.md: shop_menu rect 42 = (88,72,40x16) */
    CHECK(art_ui_texture_rect("shop_menu", 42, &r) == 0 && r.x == 88 && r.y == 72 && r.w == 40 && r.h == 16);
    CHECK(art_ui_texture_rect("shop_menu", 255, &r) == 0 && art_ui_texture_rect("shop_menu", 1000, &r2) == 0 &&
          r.x == r2.x && r.y == r2.y && r.w == r2.w && r.h == r2.h && r.w > 0);
    r = (UiRect){1, 2, 3, 4};
    CHECK(art_ui_texture_rect("shop_menu", -1, &r) != 0 && r.x == 0 && r.w == 0);
    r = (UiRect){1, 2, 3, 4};
    CHECK(art_ui_texture_rect("no_such_texture", 0, &r) != 0 && r.x == 0 && r.w == 0);
    CHECK(art_ui_texture_rect("shop_menu", 0, NULL) != 0);
}

/* Every prefix of the file, then single-byte flips: parse fails cleanly
 * or succeeds, and drawing every image of a parsed result stays in bounds
 * (ASan). */
static void fuzz(void)
{
    unsigned int size = 0;
    unsigned char *file = romfs_read("menu/dsl_bin/us/shop_menu_dsl.bin", &size);
    CHECK(file && size > 100);
    if (!file)
        return;
    Dsl *d = (Dsl *)&canvas;
    CHECK(dsl_parse(NULL, 10, &d) != 0 && d == NULL);
    CHECK(dsl_parse(file, size, NULL) != 0);
    int parsed_short = 0;
    for (unsigned int n = 0; n < size; n++) {
        d = NULL;
        if (dsl_parse(file, n, &d) == 0) {
            /* only the zero padding after the name table may be cut */
            parsed_short += n + 3 < size;
            dsl_free(d);
        } else {
            CHECK(d == NULL);
        }
    }
    CHECK(parsed_short == 0);
    unsigned char *copy = malloc(size);
    unsigned int seed = 12345;
    int drawn = 0;
    for (int round = 0; round < 3000 && copy; round++) {
        memcpy(copy, file, size);
        for (int k = 0; k < 1 + round % 3; k++) {
            seed = seed * 1103515245u + 12345u;
            unsigned int at = (seed >> 8) % size;
            seed = seed * 1103515245u + 12345u;
            copy[at] = (unsigned char)(seed >> 16);
        }
        d = NULL;
        if (dsl_parse(copy, size, &d) != 0)
            continue;
        for (int li = 0; li < 0x20; li++) {
            const DslLayout *l = dsl_layout(d, li);
            for (int i = 0; l && i < l->count; i++) {
                const DslElement *e = dsl_element(d, li, i);
                if (e->kind == DSL_IMAGE && round % 50 == 0) {
                    dsl_draw_image(&canvas, (UiRect){0, 0, UI_W, UI_H}, 100, 100, d, e);
                    drawn++;
                }
            }
        }
        dsl_free(d);
    }
    free(copy);
    printf("dsl: %u truncations, 3000 mutations, %d images drawn from mutants\n", size, drawn);
    free(file);
}

/* --------------------------------------------- the view, with stubs */

static ShopSnapshot fake;
static unsigned int queued[64];
static int nqueued, presses_left, presses_right;

int shop_read(ShopSnapshot *s) { *s = fake; return 1; }
int ui_kit_ready(void) { return 1; }
void ui_inject_buttons(unsigned int keys, int frames) { (void)frames; if (nqueued < 64) queued[nqueued++] = keys; }
int ui_input_pending(void) { return nqueued > 0; }
void ui_panel(Canvas *c, UiRect r, int tint) { (void)c, (void)r, (void)tint; }
void ui_bar(Canvas *c, UiRect r, unsigned int rgba) { (void)c, (void)r, (void)rgba; }
void ui_select_bar(Canvas *c, int key, UiRect r, unsigned int rgba) { (void)c, (void)key, (void)r, (void)rgba; }
int ui_message(Canvas *c, UiRect r, int m, int a, int i) { (void)c, (void)r, (void)m, (void)a, (void)i; return 0; }
int ui_ascii(Canvas *c, UiRect r, const char *s, int a, int i) { (void)c, (void)r, (void)s, (void)a, (void)i; return 0; }
int ui_number(Canvas *c, UiRect r, long v, int a, int i) { (void)c, (void)r, (void)v, (void)a, (void)i; return 0; }
int ui_message_width(int m) { (void)m; return 0; }
void ui_glyph(Canvas *c, int x, int y, UiGlyph g) { (void)c, (void)x, (void)y, (void)g; }
int ui_hint_bar(Canvas *c, const UiHint *h, int n, UiRect *hits)
{
    (void)c, (void)h;
    for (int i = 0; i < n; i++)
        hits[i] = (UiRect){0, 0, 0, 0};
    return n;
}
void ui_status_strip(Canvas *c, const UiStatus *s) { (void)c, (void)s; }
/* the lobby and modal paths (port/ui/textwin.h, ram.h): no windows open */
int shop_open_windows(void) { return 0; }
uint32_t ui_read32(uint32_t address) { (void)address; return 1; }
int ui_roots_only(const uint32_t *allowed, int count, uint32_t required) { (void)allowed, (void)count, (void)required; return 0; }
int textwin_read(TextWindows *out) { out->count = 0; return 0; }
void textwin_steer(const TextWindows *windows) { (void)windows; }
void textwin_draw(Canvas *c, const TextWindow *w, UiRect area, int style) { (void)c, (void)w, (void)area, (void)style; }
UiRect textwin_layout(const TextWindow *w, UiRect area, int style) { (void)w, (void)style; return area; }
int textwin_pointer(const TextWindow *w, UiRect drawn, float x, float y) { (void)w, (void)drawn, (void)x, (void)y; return 0; }
int font_draw(Canvas *c, UiRect clip, int x, int y, const unsigned char *e, int n, int p)
{
    (void)c, (void)clip, (void)x, (void)y, (void)e, (void)n, (void)p;
    return 0;
}
const unsigned char *text_message(int table, int id, int *length) { (void)table, (void)id; *length = 0; return NULL; }

extern const View view_shop;

/* One game frame: the first queued press moves the category as
 * MoveCategorySelection does on a fresh press (next / previous enabled,
 * wrapping; docs/native/views/shop.md section 5). */
static void game_frame(void)
{
    if (!nqueued)
        return;
    unsigned int k = queued[0];
    memmove(queued, queued + 1, (size_t)--nqueued * sizeof *queued);
    int step = k == 0x10 ? 1 : k == 0x20 ? -1 : 0;
    presses_right += step > 0, presses_left += step < 0;
    if (!step)
        return;
    int c = fake.category;
    do
        c = (c + step + SHOP_CATEGORIES) % SHOP_CATEGORIES;
    while (fake.category_hidden[c]);
    fake.category = c;
}

static void run_view(const SceneState *scene, int frames)
{
    ViewFrame frame;
    for (int i = 0; i < frames; i++) {
        if (view_shop.match(scene)) {
            canvas_clear(&canvas, 0);
            view_shop.build(scene, &canvas, &frame);
        }
        game_frame();
    }
}

/* Where E's art is on the canvas: the first position where every opaque
 * pixel of its art equals the canvas (what is under transparent pixels,
 * the header band's fill say, is not compared). The test does not assume
 * the view's coordinates. */
static UiRect find_art(const DslElement *e)
{
    static Canvas art;
    UiRect b = dsl_image_bounds(shop, e);
    canvas_clear(&art, 0);
    dsl_draw_image(&art, (UiRect){0, 0, UI_W, UI_H}, 0, 0, shop, e);
    if (b.w <= 0)
        return (UiRect){-1, -1, 0, 0};
    for (int y = 0; y + e->h <= UI_H; y++)
        for (int x = 0; x + e->w <= UI_W; x++) {
            int same = 1;
            for (int j = b.y; same && j < b.y + b.h; j++)
                for (int i = b.x; same && i < b.x + b.w; i++)
                    same = art.px[j][i] >> 24 != 255 || canvas.px[y + j][x + i] == art.px[j][i];
            if (same)
                return (UiRect){x, y, e->w, e->h};
        }
    return (UiRect){-1, -1, 0, 0};
}

static void view(void)
{
    SceneState scene;
    memset(&scene, 0, sizeof scene);
    scene.sub = UI_SUB_SHOP;
    memset(&fake, 0, sizeof fake);
    fake.sub = SHOP_LIST;
    fake.count = 3;
    for (int i = 0; i < 3; i++)
        fake.rows[i] = (ShopRow){1 + i, 100 * (i + 1), 0, 1, 0, 0};
    static const int hidden[SHOP_CATEGORIES] = {0, 0, 1, 0, 0, 1, 0, 0};
    memcpy(fake.category_hidden, hidden, sizeof hidden);
    fake.category = 0;
    run_view(&scene, 1);
    /* every enabled category's art is on the canvas: selected for 0,
     * unselected for the rest; hidden ones are absent */
    UiRect slot[SHOP_CATEGORIES];
    for (int c = 0; c < SHOP_CATEGORIES; c++) {
        const DslElement *sel = dsl_find(shop, 2, 0xf + 3 * c), *other = dsl_find(shop, 2, 0x10 + 3 * c);
        UiRect s = find_art(sel), o = find_art(other);
        if (hidden[c]) {
            CHECK(s.x < 0 && o.x < 0);
        } else if (c == fake.category) {
            CHECK(s.x >= 0);
        } else {
            CHECK(o.x >= 0);
        }
        slot[c] = c == fake.category ? s : o;
    }
    for (int c = 0, prev = -1; c < SHOP_CATEGORIES; c++)
        if (!hidden[c]) {
            if (prev >= 0)
                CHECK(slot[c].x > slot[prev].x);   /* left to right in category order */
            prev = c;
        }
    /* the four headers are drawn, left to right */
    static const int headers[4] = {0x3b, 0x38, 0x39, 0x3a};
    int hx = -1;
    for (int i = 0; i < 4; i++) {
        UiRect h = find_art(dsl_find(shop, 3, headers[i]));
        CHECK(h.x > hx && h.x % 8 == 0);
        hx = h.x;
    }
    /* click on category 6 (slot 4 of 6): two Left presses, the short way */
    UiEvent click = {UI_POINTER_DOWN, slot[6].x + 8.0f, slot[6].y + slot[6].h - 4.0f, 0};
    CHECK(view_shop.input(&scene, &click) == 1);
    run_view(&scene, 20);
    CHECK(fake.category == 6 && presses_left == 2 && presses_right == 0);
    UiRect now = find_art(dsl_find(shop, 2, 0xf + 3 * 6));
    CHECK(now.x >= 0);
    /* then category 1: three steps either way */
    for (int c = 0; c < SHOP_CATEGORIES; c++)
        if (!hidden[c])
            slot[c] = find_art(dsl_find(shop, 2, (c == fake.category ? 0xf : 0x10) + 3 * c));
    presses_left = presses_right = 0;
    click.x = slot[1].x + 8.0f, click.y = slot[1].y + slot[1].h - 4.0f;
    CHECK(view_shop.input(&scene, &click) == 1);
    run_view(&scene, 20);
    CHECK(fake.category == 1 && presses_left + presses_right == 3);
    /* the current tab: nothing pressed */
    presses_left = presses_right = 0;
    slot[1] = find_art(dsl_find(shop, 2, 0xf + 3 * 1));
    click.x = slot[1].x + 8.0f, click.y = slot[1].y + 8.0f;
    CHECK(view_shop.input(&scene, &click) == 1);
    run_view(&scene, 10);
    CHECK(fake.category == 1 && presses_left + presses_right == 0 && nqueued == 0);
    /* a target the game never reaches (its presses are swallowed) stops
     * after a bounded number of presses */
    slot[4] = find_art(dsl_find(shop, 2, 0x10 + 3 * 4));
    click.x = slot[4].x + 8.0f, click.y = slot[4].y + 8.0f;
    CHECK(slot[4].x >= 0 && view_shop.input(&scene, &click) == 1);
    ViewFrame frame;
    int pressed = 0;
    for (int i = 0; i < 100; i++) {
        pressed += nqueued;
        nqueued = 0;
        if (view_shop.match(&scene)) {
            canvas_clear(&canvas, 0);
            view_shop.build(&scene, &canvas, &frame);
        }
    }
    pressed += nqueued;
    nqueued = 0;
    CHECK(fake.category == 1 && pressed > 0 && pressed <= 2 * SHOP_CATEGORIES);
    printf("dsl: view tabs and headers drawn from layout art; tab clicks steer the category\n");
}

/* ------------------------------------------------------------ preview */

static void preview(const char *path)
{
    canvas_clear(&canvas, UI_RGBA(28, 24, 32, 255));
    UiRect all = {0, 0, UI_W, UI_H};
    /* left: the shop list as the view draws its headers and tabs */
    SceneState scene;
    memset(&scene, 0, sizeof scene);
    scene.sub = UI_SUB_SHOP;
    fake.category = 3;
    ViewFrame frame;
    if (view_shop.match(&scene))
        view_shop.build(&scene, &canvas, &frame);
    /* right: every tab selected (top row) and unselected (below), and the
     * four headers at their own size */
    for (int c = 0; c < SHOP_CATEGORIES; c++) {
        dsl_draw_image(&canvas, all, 336 + 24 * c, 40, shop, dsl_find(shop, 2, 0xf + 3 * c));
        dsl_draw_image(&canvas, all, 336 + 24 * c, 72, shop, dsl_find(shop, 2, 0x10 + 3 * c));
    }
    static const int headers[4] = {0x3b, 0x38, 0x39, 0x3a};
    for (int i = 0, x = 336; i < 4; i++) {
        const DslElement *e = dsl_find(shop, 3, headers[i]);
        canvas_fill(&canvas, (UiRect){x, 104, e->w, e->h}, UI_RGBA(12, 40, 72, 255));
        dsl_draw_image(&canvas, all, x, 104, shop, e);
        x += e->w + 8;
    }
    /* below: layouts 2 and 3 with the DS screen's top-left at (352, 136)
     * and (352, 150), image elements in array order, list cells left out,
     * clipped to the DS screen */
    static const int layouts[2] = {2, 3}, oy[2] = {136, 150};
    for (int k = 0; k < 2; k++) {
        const DslLayout *l = dsl_layout(shop, layouts[k]);
        for (int i = 0; l && i < l->count; i++) {
            const DslElement *e = &l->elements[i];
            if (e->kind == DSL_IMAGE)
                dsl_draw_image(&canvas, (UiRect){352, oy[k], 256, 192 - (oy[k] - 136)}, 352 + e->x, oy[k] + e->y, shop, e);
        }
    }
    CHECK(canvas_write_png(&canvas, path) == 0);
}

int main(int argc, char **argv)
{
    if (argc != 4) {
        fprintf(stderr, "usage: dsl_test ORACLE_DIR ROM PREVIEW.png\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    unsigned int rom_size;
    unsigned char *rom = load(argv[2], &rom_size);
    if (!rom || romfs_open(rom, rom_size) != 0) {
        printf("FAIL rom\n");
        return 1;
    }
    CHECK(dsl_open("shop_menu", &shop) == 0 && shop);
    if (!shop) {
        printf("FAIL shop_menu did not load\n");
        return 1;
    }
    oracle();
    api();
    fuzz();
    view();
    preview(argv[3]);
    printf("%d checks, %d failures\n", checks, failures);
    free(rom);
    return failures != 0;
}
