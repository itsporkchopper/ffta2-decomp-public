/* kit_core_test ROM EXAMPLES_DIR OUT_DIR: checks of port/kit's core. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "font.h"
#include "kit.h"
#include "kit_anim.h"
#include "kit_layout.h"
#include "kit_scene.h"
#include "kit_screen.h"
#include "kit_nc.h"
#include "kit_sprite.h"
#include "kit_view.h"
#include "kit_widgets.h"
#include "text.h"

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

static int same(const Canvas *x, const Canvas *y, UiRect r)
{
    for (int j = r.y; j < r.y + r.h; j++)
        if (memcmp(&x->px[j][r.x], &y->px[j][r.x], (size_t)r.w * sizeof x->px[0][0]) != 0)
            return 0;
    return 1;
}

static int painted(const Canvas *x, UiRect r)
{
    int n = 0;
    for (int j = r.y; j < r.y + r.h; j++)
        for (int i = r.x; i < r.x + r.w; i++)
            n += x->px[j][i] != 0;
    return n;
}

/* Nothing outside R differs from canvas Y. */
static int outside_same(const Canvas *x, const Canvas *y, UiRect r)
{
    for (int j = 0; j < UI_H; j++)
        for (int i = 0; i < UI_W; i++)
            if ((i < r.x || i >= r.x + r.w || j < r.y || j >= r.y + r.h) && x->px[j][i] != y->px[j][i])
                return 0;
    return 1;
}

static void test_draw(void)
{
    unsigned int px[4] = {UI_RGBA(255, 0, 0, 255), UI_RGBA(0, 255, 0, 255), UI_RGBA(0, 0, 255, 255), 0};
    UiImage img = {2, 2, px};
    canvas_clear(&a, 0);
    kit_image(&a, KIT_ALL, 10, 10, &img, kit_paint());
    CHECK(a.px[10][10] == px[0] && a.px[10][11] == px[1] && a.px[11][10] == px[2] && a.px[11][11] == 0, "blit 1:1");
    canvas_clear(&a, 0);
    kit_blit(&a, KIT_ALL, (UiRect){0, 0, 4, 4}, &img, (UiRect){0, 0, 2, 2}, kit_paint());
    CHECK(a.px[0][0] == px[0] && a.px[1][1] == px[0] && a.px[0][2] == px[1] && a.px[3][0] == px[2], "blit 2x nearest");
    KitPaint p = kit_paint();
    p.flip = KIT_FLIP_X;
    canvas_clear(&a, 0);
    kit_image(&a, KIT_ALL, 0, 0, &img, p);
    CHECK(a.px[0][0] == px[1] && a.px[0][1] == px[0], "flip x");
    p.flip = KIT_FLIP_Y;
    canvas_clear(&a, 0);
    kit_image(&a, KIT_ALL, 0, 0, &img, p);
    CHECK(a.px[0][0] == px[2] && a.px[1][0] == px[0], "flip y");
    p = kit_paint();
    p.alpha = 128;
    canvas_clear(&a, 0);
    kit_image(&a, KIT_ALL, 0, 0, &img, p);
    CHECK((a.px[0][0] >> 24) >= 127 && (a.px[0][0] >> 24) <= 129, "alpha %08x", a.px[0][0]);
    p = kit_paint();
    p.tint = 0xff000000u; /* black */
    canvas_clear(&a, 0);
    kit_image(&a, KIT_ALL, 0, 0, &img, p);
    CHECK(a.px[0][0] == UI_RGBA(0, 0, 0, 255), "tint %08x", a.px[0][0]);

    /* a clip is never written outside */
    UiRect clip = {100, 50, 37, 23};
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_fill(&a, clip, KIT_ALL, UI_RGBA(1, 2, 3, 255));
    kit_gradient(&a, clip, KIT_ALL, UI_RGBA(9, 9, 9, 255), UI_RGBA(200, 0, 0, 255), 0, 1);
    kit_blit(&a, clip, KIT_ALL, &img, (UiRect){0, 0, 2, 2}, kit_paint());
    kit_nine(&a, clip, (UiRect){90, 40, 80, 60}, &img, (UiRect){0, 0, 2, 2}, 1, KIT_NINE_STRETCH, kit_paint());
    kit_line(&a, clip, 0, 0, 639, 359, UI_RGBA(255, 255, 255, 255));
    kit_outline(&a, clip, (UiRect){95, 45, 60, 40}, 2, UI_RGBA(255, 255, 255, 255));
    kit_brightness(&a, clip, KIT_ALL, 8);
    kit_dim(&a, clip, KIT_ALL, 100);
    CHECK(outside_same(&a, &b, clip), "clip respected");
    CHECK(painted(&a, clip) == clip.w * clip.h, "clip filled");
    /* off-canvas rects are safe */
    kit_fill(&a, KIT_ALL, (UiRect){-50, -50, 2000, 2000}, UI_RGBA(0, 0, 0, 255));
    kit_blit(&a, KIT_ALL, (UiRect){-30, -30, 900, 700}, &img, (UiRect){0, 0, 2, 2}, kit_paint());
    kit_line(&a, KIT_ALL, -100, -100, 5000, 3000, 1);

    canvas_clear(&a, 0);
    kit_gradient(&a, KIT_ALL, (UiRect){0, 0, 4, 32}, UI_RGBA(0, 0, 0, 255), UI_RGBA(255, 255, 255, 255), 0, 0);
    CHECK(a.px[0][0] == UI_RGBA(0, 0, 0, 255) && (a.px[31][0] & 255) >= 240, "gradient ends %08x", a.px[31][0]);
    canvas_clear(&a, UI_RGBA(100, 100, 100, 255));
    kit_brightness(&a, KIT_ALL, KIT_ALL, -16);
    CHECK(a.px[5][5] == UI_RGBA(0, 0, 0, 255), "brightness -16");
    canvas_clear(&a, UI_RGBA(100, 100, 100, 255));
    kit_brightness(&a, KIT_ALL, KIT_ALL, 16);
    CHECK(a.px[5][5] == UI_RGBA(255, 255, 255, 255), "brightness 16");

    KitBitmap bm;
    CHECK(kit_bitmap_from(&bm, &img, (UiRect){0, 0, 2, 2}, kit_paint()) == 0 && bm.img.px[1] == px[1], "bitmap copy");
    UiRect bounds = kit_opaque_bounds(&bm.img, (UiRect){0, 0, 2, 2});
    CHECK(bounds.w == 2 && bounds.h == 2, "bounds");
    kit_bitmap_free(&bm);
    CHECK(kit_as_tint(UI_RGBA(10, 20, 30, 255)) == (0xff000000u | 30u << 16 | 20u << 8 | 10u), "as tint");
}

static void test_anim(void)
{
    /* UiElementRuntime.c:487-536: out over 6, back over 10, rest 8 */
    static const int wave[24] = {0, 1, 1, 2, 3, 3, 4, 3, 3, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    for (int t = 0; t < 48; t++) {
        CHECK(kit_wave(2, (unsigned int)t) == wave[t % 24], "wave 2 t%d = %d", t, kit_wave(2, (unsigned int)t));
        CHECK(kit_wave(3, (unsigned int)t) == wave[t % 24], "wave 3 t%d", t);
        CHECK(kit_wave(1, (unsigned int)t) == -wave[t % 24], "wave 1 t%d", t);
        CHECK(kit_wave(0, (unsigned int)t) == 0, "wave 0");
    }
    CHECK(kit_sin(0) == 0 && kit_cos(0) == 0x1000, "sin 0 %d cos 0 %d", kit_sin(0), kit_cos(0));
    /* the ROM table and the formula agree to a unit */
    for (unsigned int ang = 0; ang < 0x10000; ang += 0x400) {
        int s = kit_sin(ang), c = kit_cos(ang);
        CHECK(s >= -0x1000 && s <= 0x1000 && c >= -0x1000 && c <= 0x1000, "sin range");
        CHECK(abs(s * s + c * c - 0x1000000) < 0x4000, "sin^2+cos^2 at %#x: %d %d", ang, s, c);
    }
    CHECK(kit_sin(0x4000) == 0x1000 && kit_sin(0x8000) == 0 && kit_sin(0xc000) == -0x1000, "sin quarters");
    static const int frames[4] = {0, 1, 0, 2};
    for (int t = 0; t < 104; t++)
        CHECK(kit_unit_frame((unsigned int)t) == frames[t / 13 % 4], "unit frame t%d", t);
    for (int t = 0; t < 200; t++) {
        CHECK(kit_more_marker((unsigned int)t) >= 0 && kit_more_marker((unsigned int)t) <= 3, "marker range");
        CHECK(kit_cursor_bob((unsigned int)t) >= 0 && kit_cursor_bob((unsigned int)t) <= 6, "bob range");
        CHECK(kit_cursor_bob((unsigned int)t) == kit_cursor_bob((unsigned int)t + 42), "bob period");
        CHECK(kit_grid_cursor_bob((unsigned int)t) >= -4 && kit_grid_cursor_bob((unsigned int)t) <= 0, "grid bob");
    }
    CHECK(kit_window_scale(0, 0) == 0 && kit_window_scale(1, 0) == 0x300 && kit_window_scale(100, 0) == 0x1000,
          "window opens");
    CHECK(kit_window_scale(100, 1) == 0, "window closes");
    int last = 0;
    for (int t = 0; t < 8; t++) {
        int s = kit_window_scale(t, 0);
        CHECK(s >= last && s <= 0x1000, "scale monotonic");
        last = s;
    }
    CHECK(kit_message_slide(1000, 200, 0) == 0 && kit_message_slide(1000, 200, 1) == 0x100 - 200, "message rests");
    CHECK(kit_key_repeat(0) == 1 && kit_key_repeat(1) == 0 && kit_key_repeat(16) == 0, "key repeat press");
    int repeats = 0;
    for (int h = 1; h < 57; h++)
        repeats += kit_key_repeat(h);
    CHECK(repeats == 10, "key repeats %d", repeats);
    CHECK(kit_count_step(0, 100, 0) == 0 && kit_count_step(0, 100, 20) == 100 && kit_count_step(0, 100, 999) == 100,
          "count ends");
    CHECK(kit_count_step(50, 45, 5) == 45, "count down short");
    CHECK(kit_fade_level(0, -16, 16, 0) == 0 && kit_fade_level(0, -16, 16, 1000) == -16, "fade ends");
    CHECK(kit_reveal(10, 0) < 0 || kit_reveal(10, 0) >= 1000, "reveal instant %d", kit_reveal(10, 0));
    CHECK(kit_reveal(0, 1) == 1 && kit_reveal(10, 1) == 6, "reveal 2 ticks a glyph: %d", kit_reveal(10, 1));
    int dx = 99, dy = 99, opacity = -1;
    kit_transition(KIT_TRANSITION_TEXT_PANEL, 1000, 0, &dx, &dy, &opacity);
    CHECK(dx == 0 && dy == 0 && opacity == 128, "transition rest %d %d %d", dx, dy, opacity);
}

static void test_text(void)
{
    unsigned char bytes[256], plain[64];
    int n = kit_text_encode("Hello", bytes, sizeof bytes), m = text_encode_ascii("Hello", plain, sizeof plain);
    CHECK(n == m && memcmp(bytes, plain, (size_t)n) == 0, "plain markup is ASCII encoding");
    KitTextStyle st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    KitTextInfo info = kit_text_measure(bytes, n, 0, &st);
    CHECK(info.w == font_measure(plain, m) && info.lines == 1 && info.h == 16, "measure %d vs %d", info.w,
          font_measure(plain, m));
    unsigned char brace[16];
    CHECK(kit_text_encode("{{x", bytes, sizeof bytes) == text_encode_ascii("{x", brace, sizeof brace), "brace escape");
    CHECK(kit_text_encode("{nonsense}", bytes, sizeof bytes) < 0, "bad tag rejected");
    CHECK(kit_text_encode("abcdef", bytes, 3) < 0, "capacity respected");

    /* drawing equals font_draw for a plain run */
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    font_draw(&a, KIT_ALL, 40, 40, plain, m, 0);
    st.valign = KIT_TOP;
    kit_text_draw(&b, KIT_ALL, (UiRect){40, 40, 200, 16}, plain, m, &st);
    CHECK(same(&a, &b, KIT_ALL), "plain text equals font_draw");

    /* alignment moves the same pixels */
    UiRect box = {100, 100, 200, 16};
    int w = info.w;
    st.align = KIT_RIGHT;
    canvas_clear(&b, 0);
    kit_text_draw(&b, KIT_ALL, box, plain, m, &st);
    canvas_clear(&a, 0);
    font_draw(&a, KIT_ALL, box.x + box.w - w, box.y, plain, m, 0);
    CHECK(same(&a, &b, KIT_ALL), "right aligned");
    st.align = KIT_CENTER;
    canvas_clear(&b, 0);
    kit_text_draw(&b, KIT_ALL, box, plain, m, &st);
    canvas_clear(&a, 0);
    font_draw(&a, KIT_ALL, box.x + (box.w - w) / 2, box.y, plain, m, 0);
    CHECK(same(&a, &b, KIT_ALL), "centred");

    /* wrapping: every line fits, nothing is lost, the clip holds */
    const char *para = "The quick brown fox jumps over the lazy dog and keeps on running far away";
    n = kit_text_encode(para, bytes, sizeof bytes);
    st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    st.wrap = 1, st.valign = KIT_TOP;
    for (int width = 40; width <= 300; width += 13) {
        KitTextInfo wi = kit_text_measure(bytes, n, width, &st);
        CHECK(wi.lines >= 1 && wi.w <= width + 24, "wrap width %d: w %d lines %d", width, wi.w, wi.lines);
        CHECK(wi.h == 16 * wi.lines, "wrap height");
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        UiRect clip = {20, 20, width, 16 * wi.lines};
        kit_text_draw(&a, clip, clip, bytes, n, &st);
        CHECK(outside_same(&a, &b, clip), "wrapped text clipped at %d", width);
        CHECK(painted(&a, clip) > 0, "wrapped text drawn");
    }
    KitTextInfo one = kit_text_measure(bytes, n, 0, &st), many = kit_text_measure(bytes, n, 100, &st);
    CHECK(one.lines == 1 && many.lines > 3, "wrap splits: %d lines", many.lines);

    /* reveal shows a prefix */
    st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    st.valign = KIT_TOP;
    int prev = 0;
    for (int r = 0; r <= 5; r++) {
        st.reveal = r;
        canvas_clear(&a, 0);
        kit_text_draw(&a, KIT_ALL, (UiRect){0, 0, 300, 16}, plain, m, &st);
        int count = painted(&a, KIT_ALL);
        CHECK(count >= prev && (r > 0 || count == 0), "reveal %d paints %d", r, count);
        prev = count;
    }
    /* the shadow pass adds pixels down-right */
    st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    st.valign = KIT_TOP;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_text_draw(&a, KIT_ALL, (UiRect){10, 10, 300, 20}, plain, m, &st);
    st.shadow = 1, st.shadow_color = UI_RGBA(1, 1, 1, 255);
    kit_text_draw(&b, KIT_ALL, (UiRect){10, 10, 300, 20}, plain, m, &st);
    CHECK(painted(&b, KIT_ALL) > painted(&a, KIT_ALL), "shadow adds pixels");
    /* every palette block and every inline graphic draws */
    CHECK(font_palette_count() >= 20, "palette blocks %d", font_palette_count());
    for (int ink = 0; ink < font_palette_count(); ink++) {
        unsigned int colors[4];
        CHECK(font_palette_colors(ink, colors) == 0, "palette %d", ink);
    }
    for (int id = 0; id < KIT_INLINE_GRAPHICS; id++) {
        canvas_clear(&a, 0);
        int icons[2] = {1, 2};
        int adv = kit_inline_graphic(&a, KIT_ALL, 50, 50, id, 0, icons);
        CHECK(adv > 0 && painted(&a, KIT_ALL) > 0, "inline graphic %d: advance %d", id, adv);
    }
    /* a game message */
    canvas_clear(&a, 0);
    st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    info = kit_text_message(&a, KIT_ALL, (UiRect){0, 0, 400, 16}, 11001, &st);
    CHECK(info.w > 0 && painted(&a, KIT_ALL) > 0, "message 11001");
    canvas_clear(&b, 0);
    kit_text_markup(&b, KIT_ALL, (UiRect){0, 0, 400, 16}, "{msg:11001}", &st);
    CHECK(same(&a, &b, KIT_ALL), "{msg:} equals the message");
    UiImage glyph;
    CHECK(kit_glyph_image(0x41, 0, &glyph) == 0 && glyph.w > 0, "glyph image");
}

static void test_windows(void)
{
    for (int style = 0; style < KIT_FRAME_COUNT; style++) {
        int bw = 0, bh = 0;
        kit_frame_border((KitFrameStyle)style, &bw, &bh);
        CHECK(bw > 0 && bh > 0, "style %d border", style);
        UiRect r = {40, 30, 150, 90}, clip = r;
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        kit_frame(&a, KIT_ALL, r, (KitFrameStyle)style, NULL);
        CHECK(outside_same(&a, &b, clip), "style %d stays in its rect", style);
        CHECK(painted(&a, r) > r.w * r.h * 8 / 10, "style %d fills: %d", style, painted(&a, r));
        UiRect in = kit_frame_content(r, (KitFrameStyle)style);
        CHECK(in.w > 0 && in.w <= r.w && in.h > 0 && in.h <= r.h && in.x >= r.x && in.y >= r.y, "style %d content", style);
        /* scale 0x1000 is the unscaled frame; half scale is centred and smaller */
        KitFrame f = kit_frame_default();
        f.scale = 0x1000;
        kit_frame(&b, KIT_ALL, r, (KitFrameStyle)style, &f);
        CHECK(same(&a, &b, KIT_ALL), "style %d scale 1", style);
        f.scale = 0x800;
        canvas_clear(&b, 0);
        kit_frame(&b, KIT_ALL, r, (KitFrameStyle)style, &f);
        CHECK(painted(&b, KIT_ALL) < painted(&a, KIT_ALL) / 2 && painted(&b, (UiRect){r.x + r.w / 2 - 4, r.y + r.h / 2 - 4, 8, 8}) > 0,
              "style %d half scale", style);
        CHECK(painted(&b, (UiRect){r.x, r.y, 8, 8}) == 0, "style %d half scale leaves the corner", style);
        /* the palette bank changes its colours, not its shape */
        f = kit_frame_default();
        f.palette = 0;
        canvas_clear(&b, 0);
        kit_frame(&b, KIT_ALL, r, (KitFrameStyle)style, &f);
        CHECK(painted(&b, r) == painted(&a, r), "style %d bank 0 same shape", style);
        /* alpha */
        f = kit_frame_default();
        f.alpha = 15;
        canvas_clear(&b, 0);
        kit_frame(&b, KIT_ALL, r, (KitFrameStyle)style, &f);
        unsigned int centre = b.px[r.y + r.h / 2][r.x + r.w / 2];
        CHECK((centre >> 24) > 100 && (centre >> 24) < 140, "style %d alpha 15: %08x", style, centre);
        /* tiny and huge windows are safe */
        kit_frame(&b, KIT_ALL, (UiRect){0, 0, 3, 3}, (KitFrameStyle)style, NULL);
        kit_frame(&b, KIT_ALL, (UiRect){-100, -100, 2000, 1000}, (KitFrameStyle)style, NULL);
    }
    /* the top-left corner is the texture's rect 0, texel for texel */
    UiImage tex;
    UiRect corner;
    CHECK(art_ui_texture_palette("win_sys_1", 1, &tex) == 0 && art_ui_texture_rect("win_sys_1", 0, &corner) == 0, "skin");
    canvas_clear(&a, 0);
    kit_frame(&a, KIT_ALL, (UiRect){8, 8, 100, 60}, KIT_FRAME_FRAMED, NULL);
    int equal = 1;
    for (int y = 0; y < corner.h; y++)
        for (int x = 0; x < corner.w; x++)
            equal &= a.px[8 + y][8 + x] == tex.px[(corner.y + y) * tex.w + corner.x + x];
    CHECK(equal, "corner texels");

    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_message_frame(&a, KIT_ALL, 20, 20, 200, 0, NULL);
    kit_message_frame(&b, KIT_ALL, 20, 20, 200, 1, NULL);
    CHECK(painted(&a, KIT_ALL) > 0 && painted(&a, KIT_ALL) == painted(&b, KIT_ALL), "message frame mirrors");
    int mirrored = 1;
    for (int y = 0; y < KIT_MESSAGE_H; y++)
        for (int x = 0; x < 200; x++)
            mirrored &= a.px[20 + y][20 + x] == b.px[20 + y][20 + 199 - x];
    CHECK(mirrored, "message frame left is right mirrored");

    /* scrollbar: UiScrollbar_Draw.c:53-163 */
    unsigned int track = UI_RGBA(10, 20, 30, 255), thumb = UI_RGBA(200, 100, 50, 255);
    canvas_clear(&a, 0);
    kit_scrollbar_colors(&a, KIT_ALL, 100, 100, 118, 5, 20, 4, track, thumb);
    /* track 100 high from y 109; thumb 25 high at 4 * 100 / 20 = 20 */
    CHECK(a.px[109][100] == track && a.px[128][107] == track, "track top");
    CHECK(a.px[129][100] == thumb && a.px[153][107] == thumb && a.px[154][100] == track, "thumb span");
    CHECK(a.px[208][100] == track && a.px[209][100] != track, "track end");
    canvas_clear(&a, 0);
    kit_scrollbar_colors(&a, KIT_ALL, 100, 100, 118, 5, 20, 15, track, thumb);
    CHECK(a.px[208][100] == thumb && a.px[184][100] == thumb && a.px[183][100] == track, "thumb at the end");
    CHECK(kit_color_count() > 0x2f && kit_color(0x2c) != 0, "menu colours %d", kit_color_count());
    CHECK(kit_color(1 << 20) == ui_rgb555(0), "colour past the table");

    CHECK(kit_window_title_count() == 12, "window titles %d", kit_window_title_count());
    for (int sel = 2; sel < 2 + 12; sel++) {
        canvas_clear(&a, 0);
        CHECK(kit_window_title(&a, KIT_ALL, (UiRect){10, 10, 200, 60}, sel, KIT_FRAME_FRAMED, -1) > 0, "title %d", sel);
    }
    canvas_clear(&a, 0);
    kit_choice_indicator(&a, KIT_ALL, 50, 50, 1, 0, -1);
    CHECK(painted(&a, (UiRect){38, 54, 8, 8}) > 0 && painted(&a, KIT_ALL) == painted(&a, (UiRect){38, 54, 8, 8}), "indicator");
    canvas_clear(&a, 0);
    kit_more_marker_at(&a, KIT_ALL, 100, 100, 0);
    CHECK(painted(&a, KIT_ALL) > 0, "more marker");
    canvas_clear(&a, UI_RGBA(255, 255, 255, 255));
    kit_screen_dim(&a, KIT_ALL, KIT_ALL, 16);
    CHECK((a.px[0][0] & 255) > 110 && (a.px[0][0] & 255) < 135, "dim 16/31: %08x", a.px[0][0]);
    for (int mode = 0; mode < 5; mode++)
        kit_screen_overlay(&a, KIT_ALL, KIT_ALL, mode);
    kit_list_header_strip(&a, KIT_ALL, (UiRect){10, 10, 200, 100}, NULL);
    kit_list_header_signal(&a, KIT_ALL, (UiRect){10, 10, 200, 100}, NULL);
}

static int fill_cell(void *user, KitLayout *cell, int item)
{
    int *calls = user;
    (*calls)++;
    for (int i = 0; i < kit_layout_count(cell); i++) {
        KitElement *k = kit_layout_at(cell, i);
        if (k->e.kind == DSL_TEXT)
            kit_layout_format(cell, k->e.id, "Item %d", item);
        if (k->e.kind == DSL_GROUP && k->e.number_mode == 1)
            kit_layout_number(cell, k->e.id, 1000 + item, -1);
    }
    return 1;
}

static void test_layouts(const char *out_dir)
{
    int layouts = 0, elements = 0, images = 0, texts = 0, lists = 0, numbers = 0, kinds_bad = 0;
    for (int language = 0; language < KIT_LANGUAGES; language++)
    for (int f = 0; f < kit_layout_file_count(); f++) {
        CHECK(kit_set_language(language) == 0, "language %d", language);
        const char *name = kit_layout_file(f);
        int n = kit_layout_ids(name);
        CHECK(n > 0, "file %s opens", name);
        for (int index = 0; index < n; index++) {
            int id = kit_layout_id(name, index);
            KitLayout *l = NULL;
            CHECK(id >= 0 && kit_layout_open(name, id, &l) == 0, "%s layout index %d", name, index);
            if (!l)
                continue;
            layouts++;
            /* as the file has it, the kit draws what port/ui/dsl.c draws */
            const DslLayout *info = kit_layout_info(l);
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            int failed = kit_layout_draw(&a, KIT_ALL, 64, 48, l, NULL), reference_failed = 0;
            for (int i = 0; i < info->count; i++) {
                const DslElement *e = &info->elements[i];
                if (e->kind == DSL_IMAGE && (e->flags & 1))
                    reference_failed += dsl_draw_image(&b, KIT_ALL, 64 + e->x, 48 + e->y, kit_layout_dsl(l), e) != 0;
            }
            CHECK(failed == reference_failed, "%s %d: %d failures, reference %d", name, id, failed, reference_failed);
            CHECK(same(&a, &b, KIT_ALL), "%s %d: default draw equals dsl_draw_image", name, id);
            /* every kind exercised: texts set, lists filled, numbers set */
            int calls = 0, has_list = 0;
            for (int i = 0; i < kit_layout_count(l); i++) {
                KitElement *k = kit_layout_at(l, i);
                elements++;
                switch (k->e.kind) {
                case DSL_IMAGE: images++; break;
                case DSL_TEXT:
                    texts++;
                    CHECK(kit_layout_format(l, k->e.id, "T%d", k->e.id), "set text");
                    break;
                case DSL_LIST:
                    lists++, has_list = 1;
                    CHECK(kit_layout_list(l, k->e.id, 30, fill_cell, &calls), "set list");
                    kit_layout_select(l, k->e.id, 17);
                    break;
                case DSL_GROUP:
                    if (k->e.number_mode == 1) {
                        numbers++;
                        CHECK(kit_layout_number(l, k->e.id, 9876543, -1), "set number");
                    }
                    break;
                default: kinds_bad++;
                }
            }
            canvas_clear(&a, 0);
            KitLayoutDraw d = {3, -2, 96, 7, 1};
            failed = kit_layout_draw(&a, KIT_ALL, 64, 48, l, &d);
            CHECK(failed == reference_failed, "%s %d: %d failures filled", name, id, failed);
            if (has_list)
                CHECK(calls > 0, "%s %d: list cells drawn", name, id);
            /* dimmed, tinted and faded elements go through the layer path */
            for (int i = 0; i < kit_layout_count(l); i++) {
                KitElement *k = kit_layout_at(l, i);
                k->dimmed = i & 1, k->opacity = 20, k->tint = i % 3 ? 0 : 0xff8080ffu;
                k->width_percent = i % 4 ? 0 : 50;
            }
            failed = kit_layout_draw_at(&a, (UiRect){100, 100, 200, 100}, 100, 100, l, NULL);
            CHECK(failed == reference_failed, "%s %d: %d failures restyled", name, id, failed);
            kit_layout_reset(l);
            canvas_clear(&a, 0);
            kit_layout_draw(&a, KIT_ALL, 64, 48, l, NULL);
            CHECK(same(&a, &b, KIT_ALL), "%s %d: reset restores the file state", name, id);
            kit_layout_free(l);
        }
    }
    kit_set_language(KIT_US);
    CHECK(kit_set_language(4) != 0 && kit_language() == KIT_US, "language range");
    printf("layouts %d, elements %d (images %d, texts %d, lists %d, numbers %d)\n", layouts, elements, images, texts,
           lists, numbers);
    CHECK(layouts == 592, "592 layouts in the ROM, saw %d", layouts);
    CHECK(kinds_bad == 0 && images > 0 && texts > 0 && lists > 0 && numbers > 0, "every kind seen");

    /* a number group's digits (UiNumber_SetValue.c) */
    KitLayout *l = NULL;
    int found = 0;
    for (int f = 0; f < kit_layout_file_count() && !found; f++)
        for (int index = 0; index < kit_layout_ids(kit_layout_file(f)) && !found; index++) {
            if (kit_layout_open(kit_layout_file(f), kit_layout_id(kit_layout_file(f), index), &l) != 0)
                continue;
            for (int i = 0; i < kit_layout_count(l) && !found; i++) {
                KitElement *g = kit_layout_at(l, i);
                if (g->e.kind != DSL_GROUP || g->e.number_mode != 1 || g->e.match_count < 3)
                    continue;
                found = 1;
                int n = g->e.match_count;
                kit_layout_number(l, g->e.id, 7, 0);
                for (int d = 0; d < n; d++)
                    CHECK(g[1 + d].visible == (d == n - 1), "blank padded digit %d", d);
                CHECK(g[n].e.rect == g->e.digit_rect_base + 7, "last digit rect");
                kit_layout_number(l, g->e.id, 7, 1);
                for (int d = 0; d < n; d++)
                    CHECK(g[1 + d].visible && g[1 + d].e.rect == g->e.digit_rect_base + (d == n - 1 ? 7 : 0), "zero padded");
                kit_layout_number(l, g->e.id, 2000000000, 1);
                for (int d = 0; d < n && n <= 8; d++)
                    CHECK(g[1 + d].e.rect == g->e.digit_rect_base + 9, "clamped to nines");
            }
            if (!found)
                kit_layout_free(l), l = NULL;
        }
    CHECK(found, "a number group exists");
    kit_layout_free(l);

    /* a list: selection scrolls it into view, cells hit-test */
    CHECK(kit_layout_open("shop_menu", 3, &l) == 0, "shop_menu 3");
    if (l) {
        int calls = 0, list_id = -1;
        for (int i = 0; i < kit_layout_count(l); i++)
            if (kit_layout_at(l, i)->e.kind == DSL_LIST)
                list_id = kit_layout_at(l, i)->e.id;
        CHECK(list_id >= 0, "shop list");
        KitElement *k = kit_layout_find(l, list_id);
        kit_layout_list(l, list_id, 40, fill_cell, &calls);
        kit_layout_select(l, list_id, 9);
        CHECK(k->scroll_row == 9 - k->e.rows + 1, "scrolled to %d", k->scroll_row);
        canvas_clear(&a, 0);
        kit_layout_draw(&a, KIT_ALL, 100, 60, l, NULL);
        CHECK(calls == k->e.rows * k->e.cols, "cells drawn %d", calls);
        UiRect cell = kit_layout_cell_rect(l, list_id, 9, 100, 60), all = kit_layout_list_rect(l, list_id, 100, 60);
        CHECK(cell.w > 0 && cell.y + cell.h == all.y + all.h, "selected cell is the last row");
        CHECK(kit_layout_cell_at(l, list_id, 100, 60, cell.x + 1, cell.y + 1) == 9, "cell hit");
        CHECK(kit_layout_cell_rect(l, list_id, 0, 100, 60).w == 0, "scrolled-out cell");
        kit_layout_select(l, list_id, 0);
        CHECK(k->scroll_row == 0, "scrolled back");
        char path[512];
        snprintf(path, sizeof path, "%s/layout-shop.png", out_dir);
        kit_canvas_write_png(&a, KIT_ALL, path);
        kit_layout_free(l);
    }
}

static void test_widgets(const char *out_dir)
{
    canvas_clear(&a, UI_RGBA(20, 30, 60, 255));
    KitMessage m = {0, 5, 0, -1, 1, 0, 9, -1, 300};
    UiRect win = kit_message_window_markup(&a, KIT_ALL, (UiRect){8, 8, 420, 150}, "A message with a face.", &m);
    CHECK(win.w == 300 && win.h == KIT_MESSAGE_H && win.x == 8 && win.y == 8, "message window rect");
    m.placement = 3;
    win = kit_message_window_markup(&a, KIT_ALL, (UiRect){8, 8, 420, 150}, "Right.", &m);
    CHECK(win.x == 8 + 420 - 300 && win.y == 8 + 150 - 64, "placement 3");
    KitRow rows[] = {{"One", "1", 0, 1}, {"Two", "2", 0, -1}, {"Three", NULL, 1, 2}, {"Four", "4", 0, -1},
                     {"Five", "5", 0, -1}, {"Six", "6", 0, -1}};
    UiRect hits[6];
    KitList list = kit_list_default();
    list.selected = 4, list.first = 2, list.visible = 3, list.hits = hits;
    kit_list_window(&a, KIT_ALL, (UiRect){440, 8, 190, 80}, rows, 6, &list);
    CHECK(hits[0].w == 0 && hits[1].w == 0 && hits[2].w > 0 && hits[4].w > 0 && hits[5].w == 0, "list hits");
    CHECK(hits[3].y == hits[2].y + 16, "list rows 16 apart");
    UiRect need = kit_list_window_size(rows, 6, 3, KIT_FRAME_LIST);
    CHECK(need.w > 40 && need.h == 16 * 3 + 8, "list size %d x %d", need.w, need.h);
    KitBox box = kit_box_default();
    UiRect tb = kit_text_box_markup(&a, KIT_ALL, (UiRect){440, 100, 190, 60}, "Sure?", &box);
    unsigned char sure[16];
    int n = text_encode_ascii("Sure?", sure, sizeof sure);
    CHECK(tb.w == font_measure(sure, n) + 16 && tb.h == 24, "text box size %d x %d", tb.w, tb.h);

    for (int f = 0; f < KIT_DIGITS_COUNT; f++) {
        KitNumber num = {5, 1, KIT_LEFT, 0, 0, {0}};
        int w = kit_number(&a, KIT_ALL, 20 + 90 * f, 220, (KitDigits)f, 123, &num);
        CHECK(w > 0, "digit family %d", f);
        CHECK(kit_number(NULL, KIT_ALL, 0, 0, (KitDigits)f, 123, &num) == w, "number measures");
    }
    canvas_clear(&b, 0);
    kit_gauge(&b, KIT_ALL, (UiRect){0, 0, 100, 4}, 25, 100, 2, 1);
    CHECK(b.px[0][24] != b.px[0][25], "gauge edge");
    kit_gauge_art(&a, KIT_ALL, 20, 180, 0, 65);
    kit_gauge_art(&a, KIT_ALL, 20, 192, 140, 0);
    kit_forecast_bar(&a, KIT_ALL, 180, 180, 80);
    kit_vertical_gauge(&a, KIT_ALL, 260, 170, 60, 0);
    for (int i = 0; i < 22; i++)
        CHECK(kit_status_icon(&a, KIT_ALL, 20 + 18 * i, 240, i, kit_paint()) == 0, "status icon %d", i);
    CHECK(kit_unit_picture(&a, KIT_ALL, 300, 170, 0, 13, kit_paint()) == 0, "unit picture");
    CHECK(kit_item_icon(&a, KIT_ALL, 340, 170, 1, kit_paint()) == 0, "item icon");
    CHECK(kit_item_row(&a, KIT_ALL, (UiRect){340, 190, 200, 16}, 1, NULL) > 0, "item row");
    CHECK(kit_face(&a, KIT_ALL, (UiRect){480, 240, 64, 80}, 3, 1, KIT_FACE_BOTTOM, kit_paint()) == 0, "face");
    CHECK(kit_face(&a, KIT_ALL, (UiRect){550, 240, 64, 80}, 3, 0, KIT_FACE_CENTER, kit_paint()) == 0, "face centred");
    CHECK(kit_face(NULL, KIT_ALL, KIT_ALL, 0, 0, 0, kit_paint()) != 0, "face 0 fails");
    CHECK(kit_sprite(&a, KIT_ALL, 0, 300, "com_signal", 12, 0, kit_paint()) == 0, "sprite");
    CHECK(kit_sprite(&a, KIT_ALL, 0, 300, "no_such_texture", 0, 0, kit_paint()) != 0, "missing sprite fails");
    CHECK(kit_three_slice(&a, KIT_ALL, (UiRect){40, 300, 120, 12}, "Hensei_4bit", 24, 0, 8, 8, 0, kit_paint()) == 0, "slice");
    kit_sword_cursor(&a, KIT_ALL, 460, 60, 3);
    kit_grid_cursor(&a, KIT_ALL, 480, 60, 3);
    kit_scroll_arrow(&a, KIT_ALL, 580, 200, 1);
    kit_page_arrow(&a, KIT_ALL, 580, 220, 1);
    for (int device = 0; device < 2; device++)
        for (int pad = 0; pad < UI_PAD_COUNT; pad++)
            for (int g = 0; g < UI_GLYPH_COUNT; g++) {
                canvas_clear(&b, 0);
                int w = kit_button(&b, KIT_ALL, 10, 10, (UiGlyph)g, (UiDevice)device, (UiPadLayout)pad);
                CHECK(w >= 16 && painted(&b, (UiRect){10, 10, w, 16}) > 0 &&
                          painted(&b, KIT_ALL) == painted(&b, (UiRect){10, 10, w, 16}),
                      "button %d/%d/%d width %d", device, pad, g, w);
                CHECK(kit_button(NULL, KIT_ALL, 0, 0, (UiGlyph)g, (UiDevice)device, (UiPadLayout)pad) == w, "button measures");
            }
    KitHint hints[] = {{UI_GLYPH_A, "Confirm"}, {UI_GLYPH_B, "Back"}};
    UiRect hint_hits[2];
    kit_hint_bar(&a, KIT_ALL, (UiRect){0, 344, 640, 16}, hints, 2, NULL, hint_hits);
    CHECK(hint_hits[0].w > 16 && hint_hits[1].x > hint_hits[0].x && hint_hits[1].x + hint_hits[1].w <= 640, "hint hits");
    const char *tabs[] = {"One", "Two"};
    CHECK(kit_text_tabs(&a, KIT_ALL, (UiRect){20, 264, 300, 16}, tabs, 2, 1, NULL) > 0, "tabs");
    kit_label_value(&a, KIT_ALL, (UiRect){340, 264, 120, 16}, "Gil", "12", 0, 12);
    kit_page_count(&a, KIT_ALL, (UiRect){340, 280, 120, 16}, 1, 3, 0);
    char path[512];
    snprintf(path, sizeof path, "%s/widgets.png", out_dir);
    CHECK(kit_canvas_write_png(&a, KIT_ALL, path) == 0, "write %s", path);
}

static void test_scene(const char *examples, const char *out_dir)
{
    static const char *const names[] = {"tavern", "primitives", "widescreen", "assets", "banner"};
    for (int i = 0; i < 5; i++) {
        char path[512], out[512], error[256];
        snprintf(path, sizeof path, "%s/%s.kit", examples, names[i]);
        snprintf(out, sizeof out, "%s/%s.png", out_dir, names[i]);
        canvas_clear(&a, 0);
        int failed = kit_scene_draw_file(&a, KIT_ALL, path, 7, error, sizeof error);
        CHECK(failed == 0, "%s: %d failed lines: %s", path, failed, error);
        CHECK(painted(&a, KIT_ALL) > UI_W * UI_H / 2, "%s draws", names[i]);
        CHECK(kit_canvas_write_png(&a, KIT_ALL, out) == 0, "write %s", out);
    }
    char error[256];
    canvas_clear(&a, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "fill 0 0 10 10 #ff0000\nnonsense 1 2\nfill 0 0\npiece 0 0 nope 0\n", 0, error,
                         sizeof error) == 3,
          "bad lines counted: %s", error);
    CHECK(strncmp(error, "line 2", 6) == 0, "first error names its line: %s", error);
    CHECK(a.px[5][5] == UI_RGBA(255, 0, 0, 255), "good lines still draw");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_scene_draw(&a, KIT_ALL, "origin 100 50\nclip 0 0 20 20\nfill -50 -50 500 500 #00ff00\n", 0, NULL, 0);
    kit_fill(&b, KIT_ALL, (UiRect){100, 50, 20, 20}, UI_RGBA(0, 255, 0, 255));
    CHECK(same(&a, &b, KIT_ALL), "origin and clip");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_scene_draw(&a, KIT_ALL, "frame 10 10 120 80 style=list palette=0 alpha=20\n", 0, NULL, 0);
    KitFrame f = kit_frame_default();
    f.palette = 0, f.alpha = 20;
    kit_frame(&b, KIT_ALL, (UiRect){10, 10, 120, 80}, KIT_FRAME_LIST, &f);
    CHECK(same(&a, &b, KIT_ALL) && painted(&a, KIT_ALL) > 0, "scene frame equals kit_frame");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "layout shop_menu 3 20 30\n  set 63 items=12 select=2\n", 0, error, sizeof error) == 0,
          "scene layout: %s", error);
    CHECK(painted(&a, KIT_ALL) > 0, "scene layout draws");
}

/* B must equal A moved by DX, DY: every pixel A has inside the canvas
 * after the move, and nothing else. */
static int translated(const Canvas *x, const Canvas *y, int dx, int dy)
{
    for (int j = 0; j < UI_H; j++)
        for (int i = 0; i < UI_W; i++) {
            int sx = i - dx, sy = j - dy;
            unsigned int want = sx >= 0 && sy >= 0 && sx < UI_W && sy < UI_H ? x->px[sy][sx] : 0;
            if (y->px[j][i] != want)
                return 0;
        }
    return 1;
}

/* As translated, but pixels of B whose source lies off A's canvas are not
 * judged (art that hangs off A's edge shows in B). */
static int translated_where_seen(const Canvas *x, const Canvas *y, int dx, int dy)
{
    for (int j = 0; j < UI_H; j++)
        for (int i = 0; i < UI_W; i++) {
            int sx = i - dx, sy = j - dy;
            if (sx >= 0 && sy >= 0 && sx < UI_W && sy < UI_H && y->px[j][i] != x->px[sy][sx])
                return 0;
        }
    return 1;
}

static int fill_plain(void *user, KitLayout *cell, int item)
{
    (void)user, (void)cell, (void)item;
    return 1;
}

/* 16:9: the canvas's shape, the placement helpers, and that no primitive
 * is tied to the DS's 256 x 192 screen. */
static void test_widescreen(const char *out_dir)
{
    CHECK(UI_W * 9 == UI_H * 16, "canvas %d x %d is 16:9", UI_W, UI_H);
    UiRect canvas = kit_canvas();
    CHECK(canvas.w == UI_W && canvas.h == UI_H, "canvas rect");
    UiRect r = kit_place(100, 50, canvas, KIT_AT_BOTTOM_RIGHT, 8, 4);
    CHECK(r.x == UI_W - 108 && r.y == UI_H - 54 && r.w == 100 && r.h == 50, "place bottom right");
    r = kit_place(100, 50, canvas, KIT_AT_CENTERED, 0, 0);
    CHECK(r.x == 270 && r.y == 155, "place centred");
    r = kit_ds_screen(KIT_AT_CENTERED, 0, 0);
    CHECK(r.x == 192 && r.y == 84 && r.w == 256 && r.h == 192, "DS screen centred");
    UiRect main_screen, sub_screen;
    kit_ds_pair(16, &main_screen, &sub_screen);
    CHECK(main_screen.x == 56 && sub_screen.x == 328 && sub_screen.x + sub_screen.w == UI_W - 56, "DS pair");
    /* 4:3 art on 16:9 */
    r = kit_fit(256, 192, canvas, KIT_FIT_CONTAIN, KIT_AT_CENTERED);
    CHECK(r.w == 480 && r.h == 360 && r.x == 80 && r.y == 0, "contain %d %d %d %d", r.x, r.y, r.w, r.h);
    r = kit_fit(256, 192, canvas, KIT_FIT_COVER, KIT_AT_CENTERED);
    CHECK(r.w == 640 && r.h == 480 && r.x == 0 && r.y == -60, "cover %d %d %d %d", r.x, r.y, r.w, r.h);
    r = kit_fit(256, 192, canvas, KIT_FIT_INTEGER, KIT_AT_CENTERED);
    CHECK(r.w == 256 && r.h == 192, "integer fit");
    r = kit_fit(256, 192, canvas, KIT_FIT_STRETCH, 0);
    CHECK(r.w == 640 && r.h == 360, "stretch");
    UiRect cols[3], rows[2], part, rest;
    kit_columns(canvas, 3, 8, cols);
    CHECK(cols[0].x == 0 && cols[1].x == cols[0].w + 8 && cols[2].x + cols[2].w == UI_W, "columns");
    kit_rows(canvas, 2, 4, rows);
    CHECK(rows[1].y == rows[0].h + 4 && rows[1].y + rows[1].h == UI_H, "rows");
    kit_split(canvas, 200, 1, 0, 8, &part, &rest);
    CHECK(part.x == 440 && part.w == 200 && rest.x == 0 && rest.w == 432, "split");
    UiRect dst;
    CHECK(kit_output_scale(1920, 1080, &dst) == 3 && dst.x == 0 && dst.y == 0 && dst.w == 1920 && dst.h == 1080, "1080p");
    CHECK(kit_output_scale(1280, 720, &dst) == 2 && dst.w == 1280, "720p");
    CHECK(kit_output_scale(3840, 2160, &dst) == 6 && dst.h == 2160, "4K");
    CHECK(kit_output_scale(1920, 1200, &dst) == 3 && dst.y == 60, "16:10 letterboxed");
    /* slides enter from the area's edge and rest where asked */
    CHECK(kit_slide_in(0, 400, 200, 1, canvas, 0x18, 0) == UI_W && kit_slide_in(1000, 400, 200, 1, canvas, 0x18, 0) == 400,
          "slide in from the right edge");
    CHECK(kit_slide_in(0, 40, 200, 0, canvas, 16, 5) == -200 && kit_slide_in(5, 40, 200, 0, canvas, 16, 5) == -200 &&
              kit_slide_in(6, 40, 200, 0, canvas, 16, 5) == -184 && kit_slide_in(1000, 40, 200, 0, canvas, 16, 5) == 40,
          "slide in from the left edge");
    CHECK(kit_slide_out(1000, 400, 200, 1, canvas, 16) == UI_W && kit_slide_out(1000, 40, 200, 0, canvas, 16) == -200,
          "slide out");
    /* on the DS's own area the wide slide is the game's */
    UiRect ds = {0, 0, KIT_DS_W, KIT_DS_H};
    for (int t = 0; t < 20; t++) {
        CHECK(kit_slide_in(t, 0, 136, 0, ds, 0x18, 0) == kit_message_slide(t, 136, 0), "message slide left t%d", t);
        CHECK(kit_slide_in(t, 256 - 136, 136, 1, ds, 0x18, 0) == kit_message_slide(t, 136, 1), "message slide right t%d", t);
        CHECK(kit_slide_in(t, 100, 80, 1, ds, 16, 5) == kit_list_slide(t, 100, 80, 1), "list slide right t%d", t);
    }

    /* backdrops fill a 16:9 area from small art */
    unsigned int px[4] = {UI_RGBA(255, 0, 0, 255), UI_RGBA(0, 255, 0, 255), UI_RGBA(0, 0, 255, 255),
                          UI_RGBA(255, 255, 0, 255)};
    UiImage img = {2, 2, px};
    static const KitBackdrop full[] = {KIT_BACKDROP_COVER, KIT_BACKDROP_STRETCH, KIT_BACKDROP_TILE, KIT_BACKDROP_EXTEND,
                                       KIT_BACKDROP_MIRROR};
    for (int i = 0; i < 5; i++) {
        canvas_clear(&a, 0);
        kit_backdrop(&a, KIT_ALL, canvas, &img, full[i], KIT_AT_CENTERED, kit_paint());
        CHECK(painted(&a, KIT_ALL) == UI_W * UI_H, "backdrop mode %d fills 16:9: %d", full[i], painted(&a, KIT_ALL));
    }
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    UiRect area = {300, 100, 200, 90};
    kit_backdrop(&a, KIT_ALL, area, &img, KIT_BACKDROP_TILE, KIT_AT_TOP_LEFT, kit_paint());
    CHECK(outside_same(&a, &b, area) && painted(&a, area) == area.w * area.h, "backdrop stays in its area");
    CHECK(a.px[100][300] == px[0] && a.px[100][301] == px[1] && a.px[101][302] == px[2], "tiles from the anchor");
    canvas_clear(&a, 0);
    kit_backdrop(&a, KIT_ALL, canvas, &img, KIT_BACKDROP_EXTEND, KIT_AT_CENTERED, kit_paint());
    CHECK(a.px[0][0] == px[0] && a.px[0][UI_W - 1] == px[1] && a.px[UI_H - 1][0] == px[2] && a.px[UI_H - 1][UI_W - 1] == px[3],
          "extend runs the corners out");
    canvas_clear(&a, 0);
    kit_backdrop(&a, KIT_ALL, canvas, &img, KIT_BACKDROP_CONTAIN, KIT_AT_CENTERED, kit_paint());
    CHECK(painted(&a, KIT_ALL) == 360 * 360, "contain letterboxes: %d", painted(&a, KIT_ALL));

    /* every drawing primitive is the same pixels wherever it is put: far
     * right and bottom of the canvas, past where a DS screen ends */
    static const int moves[][2] = {{384, 168}, {300, 0}, {0, 168}, {517, 233}};
    for (int k = 0; k < 4; k++) {
        int dx = moves[k][0], dy = moves[k][1];
        for (int style = 0; style < KIT_FRAME_COUNT; style++) {
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            kit_frame(&a, KIT_ALL, (UiRect){0, 0, 120, 90}, (KitFrameStyle)style, NULL);
            kit_frame(&b, KIT_ALL, (UiRect){dx, dy, 120, 90}, (KitFrameStyle)style, NULL);
            CHECK(translated(&a, &b, dx, dy), "frame %d at +%d,+%d", style, dx, dy);
        }
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        KitMessage m = {0, 5, 0, -1, 1, 0, 3, -1, 0};
        kit_message_window_markup(&a, KIT_ALL, (UiRect){0, 70, 120, 120}, "Hello there {A}", &m);
        kit_message_window_markup(&b, KIT_ALL, (UiRect){dx, 70 + dy, 120, 120}, "Hello there {A}", &m);
        CHECK(translated(&a, &b, dx, dy), "message window at +%d,+%d", dx, dy);
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        KitRow rows[] = {{"One", "1", 0, 1}, {"Two", "2", 1, -1}, {"Three", "3", 0, 2}, {"Four", "4", 0, -1}};
        KitList list = kit_list_default();
        list.selected = 1, list.visible = 3, list.header = 1;
        kit_list_window(&a, KIT_ALL, (UiRect){0, 0, 120, 90}, rows, 4, &list);
        kit_list_window(&b, KIT_ALL, (UiRect){dx, dy, 120, 90}, rows, 4, &list);
        CHECK(translated(&a, &b, dx, dy), "list window at +%d,+%d", dx, dy);
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        for (int pass = 0; pass < 2; pass++) {
            Canvas *c = pass ? &b : &a;
            int x = pass ? dx : 0, y = pass ? dy : 0;
            KitNumber n = {4, 1, KIT_LEFT, 0, 0, {0}};
            kit_number(c, KIT_ALL, x + 2, y + 2, KIT_DIGITS_LARGE, 1234, &n);
            kit_gauge_art(c, KIT_ALL, x + 2, y + 16, 0, 60);
            kit_forecast_bar(c, KIT_ALL, x + 2, y + 28, 70);
            kit_vertical_gauge(c, KIT_ALL, x + 80, y + 2, 50, 0);
            kit_status_icon(c, KIT_ALL, x + 2, y + 52, 3, kit_paint());
            kit_item_icon(c, KIT_ALL, x + 20, y + 52, 1, kit_paint());
            kit_unit_picture(c, KIT_ALL, x + 40, y + 50, 2, 0, kit_paint());
            kit_face(c, KIT_ALL, (UiRect){x + 2, y + 90, 64, 96}, 3, 0, KIT_FACE_BOTTOM, kit_paint());
            kit_sword_cursor(c, KIT_ALL, x + 90, y + 80, 4);
            kit_scrollbar(c, KIT_ALL, x + 110, y + 4, 80, 3, 9, 2, 0x2e, 0x2f);
            kit_button(c, KIT_ALL, x + 70, y + 100, UI_GLYPH_A, UI_DEVICE_GAMEPAD, UI_PAD_DS);
            kit_button(c, KIT_ALL, x + 70, y + 120, UI_GLYPH_START, UI_DEVICE_KEYBOARD, UI_PAD_DS);
            kit_choice_indicator(c, KIT_ALL, x + 20, y + 140, 1, 0, -1);
            kit_more_marker_at(c, KIT_ALL, x + 100, y + 150, 5);
            KitTextStyle st = kit_text_style(9, KIT_CENTER);
            st.wrap = 1, st.shadow = 1;
            kit_text_markup(c, KIT_ALL, (UiRect){x, y + 150, 120, 40}, "Wrapped {icon:3} text {B}", &st);
        }
        CHECK(translated(&a, &b, dx, dy), "widgets at +%d,+%d", dx, dy);
    }
    /* every layout of the ROM, at the DS screen's place and at the far
     * corner: same pixels, nothing cut at x 256 or y 192 */
    int moved = 0;
    for (int f = 0; f < kit_layout_file_count(); f++) {
        const char *name = kit_layout_file(f);
        for (int index = 0; index < kit_layout_ids(name); index++) {
            KitLayout *l = NULL;
            if (kit_layout_open(name, kit_layout_id(name, index), &l) != 0)
                continue;
            for (int i = 0; i < kit_layout_count(l); i++) {
                KitElement *k = kit_layout_at(l, i);
                if (k->e.kind == DSL_TEXT)
                    kit_layout_format(l, k->e.id, "T%d", i);
                if (k->e.kind == DSL_LIST)
                    kit_layout_list(l, k->e.id, 20, fill_plain, NULL), kit_layout_select(l, k->e.id, 3);
            }
            /* origin-relative, so layouts with far or negative DS positions stay on the canvas */
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            kit_layout_draw_at(&a, KIT_ALL, 120, 80, l, NULL);
            kit_layout_draw_at(&b, KIT_ALL, 384, 168, l, NULL);
            CHECK(translated_where_seen(&a, &b, 264, 88), "%s layout %d moved to the far corner", name,
                  kit_layout_id(name, index));
            CHECK(painted(&a, KIT_ALL) == 0 || painted(&b, (UiRect){256, 0, UI_W - 256, UI_H}) > 0,
                  "%s layout %d draws past x 256", name, kit_layout_id(name, index));
            moved++;
            kit_layout_free(l);
        }
    }
    CHECK(moved == 148, "148 layouts moved: %d", moved);
    /* a DS-shaped screen composed in the middle of a 16:9 one, at 1x and 3x */
    canvas_clear(&a, UI_RGBA(16, 20, 40, 255));
    UiRect screen = kit_ds_screen(KIT_AT_CENTERED, 0, 0);
    kit_outline(&a, KIT_ALL, kit_inset(screen, -1), 1, UI_RGBA(255, 255, 255, 96));
    KitLayout *l = NULL;
    if (kit_layout_open("shop_menu", 3, &l) == 0) {
        kit_layout_draw(&a, KIT_ALL, screen.x, screen.y, l, NULL);
        kit_layout_free(l);
    }
    KitMessage wide = {2, 0, 0, -1, 1, 0, 0, -1, 0};
    UiRect win = kit_message_window_markup(&a, KIT_ALL, canvas, "A message window as wide as the 16:9 canvas.", &wide);
    CHECK(win.w == UI_W && win.y == UI_H - KIT_MESSAGE_H, "full-width message window %d", win.w);
    char path[512];
    snprintf(path, sizeof path, "%s/widescreen-1080p.png", out_dir);
    CHECK(kit_canvas_write_png_scaled(&a, KIT_ALL, 3, path) == 0, "write %s", path);
}

static void fill_view(Canvas *c, UiRect clip, int x, int y, void *user)
{
    (void)user;
    /* a screen-sized checker that also tries to draw past its screen */
    kit_fill(c, clip, (UiRect){x - 50, y - 50, 356, 292}, 0xff203040u);
    kit_fill(c, clip, (UiRect){x, y, 128, 96}, 0xff0000ffu);
    kit_fill(c, clip, (UiRect){x + 128, y + 96, 128, 96}, 0xff00ff00u);
}

/* Game-shaped content fitted into 16:9 areas (kit_view.h) and the scene
 * commands for the asset modules. */
static void test_views(void)
{
    UiRect none = {0, 0, 0, 0};
    /* 1:1 in place: only the screen is drawn, at the anchor */
    canvas_clear(&a, 0);
    UiRect area = {300, 100, 320, 240};
    UiRect box = kit_view(&a, KIT_ALL, area, KIT_FIT_NONE, KIT_AT_TOP_LEFT, 256, 192, fill_view, NULL);
    CHECK(box.x == 300 && box.y == 100 && box.w == 256 && box.h == 192, "view box %d,%d %dx%d", box.x, box.y, box.w, box.h);
    canvas_clear(&b, 0);
    CHECK(outside_same(&a, &b, box) && painted(&a, box) == 256 * 192, "a 1:1 view is cut at its screen");
    CHECK(a.px[100][300] == 0xff0000ffu && a.px[291][555] == 0xff00ff00u && a.px[100][555] == 0xff203040u, "view corners");
    /* cover: the whole 16:9 canvas is filled from a 4:3 screen */
    canvas_clear(&a, 0);
    box = kit_view(&a, KIT_ALL, KIT_ALL, KIT_FIT_COVER, KIT_AT_CENTERED, 256, 192, fill_view, NULL);
    CHECK(box.w == 640 && box.h == 480 && painted(&a, KIT_ALL) == UI_W * UI_H, "cover fills the canvas (%dx%d)", box.w, box.h);
    CHECK(a.px[70][10] == 0xff0000ffu && a.px[300][630] == 0xff00ff00u, "cover keeps the picture's sides");
    /* contain, integer and stretch stay inside the area; the clip bounds them further */
    static const KitFit fits[] = {KIT_FIT_CONTAIN, KIT_FIT_INTEGER, KIT_FIT_STRETCH, KIT_FIT_COVER, KIT_FIT_NONE};
    for (int i = 0; i < 5; i++) {
        canvas_clear(&a, 0);
        area = (UiRect){40, 20, 560, 300};
        box = kit_view(&a, KIT_ALL, area, fits[i], KIT_AT_CENTERED, 256, 192, fill_view, NULL);
        CHECK(box.w > 0 && outside_same(&a, &b, area) && painted(&a, area) > 0, "fit %d stays in its area", i);
        canvas_clear(&a, 0);
        UiRect clip = {100, 60, 80, 50};
        kit_view(&a, clip, area, fits[i], KIT_AT_CENTERED, 256, 192, fill_view, NULL);
        CHECK(outside_same(&a, &b, clip), "fit %d respects the clip", i);
    }
    /* a view off the canvas edge is cut, not wrapped */
    canvas_clear(&a, 0);
    kit_view(&a, KIT_ALL, (UiRect){500, 250, 400, 300}, KIT_FIT_NONE, KIT_AT_TOP_LEFT, 256, 192, fill_view, NULL);
    CHECK(outside_same(&a, &b, (UiRect){500, 250, 140, 110}) && painted(&a, KIT_ALL) == 140 * 110, "view off the edge");
    canvas_clear(&a, 0);
    box = kit_view(&a, KIT_ALL, KIT_ALL, KIT_FIT_COVER, 0, 0, 192, fill_view, NULL);
    CHECK(box.w == 0, "bad size");
    box = kit_view(&a, KIT_ALL, KIT_ALL, KIT_FIT_COVER, 0, 2000, 192, fill_view, NULL);
    CHECK(box.w == 0, "too wide");
    box = kit_view(&a, KIT_ALL, KIT_ALL, KIT_FIT_COVER, 0, 256, 192, NULL, NULL);
    CHECK(box.w == 0, "no draw");
    box = kit_view(&a, KIT_ALL, none, KIT_FIT_COVER, 0, 256, 192, fill_view, NULL);
    CHECK(box.w == 0 && painted(&a, KIT_ALL) == 0, "empty area draws nothing");

    /* every display instance: the 1:1 view equals the raw draw at the game's origin cut to the screen,
     * and a cover view of a banner reaches both sides of the canvas */
    static KitDisplay d;
    int reached = 0;
    for (int i = 0; i < kit_display_count(); i++) {
        const KitDisplayInfo *info = kit_display_info(i);
        if (kit_display_open(i, "us", &d) != 0) {
            CHECK(0, "display %d opens", i);
            continue;
        }
        int tick = info->ticks / 2;
        UiRect screen = kit_ds_screen(KIT_AT_BOTTOM_RIGHT, 4, 4);
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        box = kit_view_display(&a, KIT_ALL, kit_canvas(), KIT_FIT_NONE, KIT_AT_BOTTOM_RIGHT, &d, tick, NULL);
        screen = kit_place(KIT_DS_W, KIT_DS_H, kit_canvas(), KIT_AT_BOTTOM_RIGHT, 0, 0);
        int ox = info->has_origin ? info->origin_x : KIT_DS_W / 2, oy = info->has_origin ? info->origin_y : KIT_DS_H / 2;
        kit_display_draw(&b, screen, screen.x + ox, screen.y + oy, &d, tick, NULL);
        CHECK(box.x == screen.x && box.y == screen.y && same(&a, &b, KIT_ALL), "display %s: 1:1 view = raw draw in its screen", info->name);
        canvas_clear(&a, 0);
        kit_view_display(&a, KIT_ALL, kit_canvas(), KIT_FIT_COVER, KIT_AT_CENTERED, &d, tick, NULL);
        if (painted(&a, (UiRect){0, 0, 8, UI_H}) > 0 && painted(&a, (UiRect){UI_W - 8, 0, 8, UI_H}) > 0)
            reached++;
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        area = (UiRect){100, 50, 300, 200};
        kit_view_display(&a, KIT_ALL, area, KIT_FIT_CONTAIN, KIT_AT_CENTERED, &d, tick, NULL);
        CHECK(outside_same(&a, &b, area), "display %s: contained", info->name);
    }
    CHECK(reached >= 3, "cover banners reach both canvas edges (%d do)", reached);
    CHECK(kit_view_display(&a, KIT_ALL, kit_canvas(), KIT_FIT_COVER, 0, NULL, 0, NULL).w == 0, "no display");

    /* a sub-screen scene's view is its top 256 x 192 */
    for (int i = 0; i < kit_nc_scene_count(); i++) {
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        box = kit_view_scene(&a, KIT_ALL, kit_canvas(), KIT_FIT_NONE, KIT_AT_TOP_RIGHT, i);
        kit_nc_scene_draw(&b, box, i, box.x, box.y);
        CHECK(box.w == KIT_DS_W && box.h == KIT_DS_H && same(&a, &b, KIT_ALL) && painted(&a, box) == KIT_DS_W * KIT_DS_H &&
                  painted(&a, KIT_ALL) == KIT_DS_W * KIT_DS_H,
              "scene %d view", i);
    }
    CHECK(kit_view_scene(&a, KIT_ALL, kit_canvas(), KIT_FIT_NONE, 0, -1).w == 0 &&
              kit_view_scene(&a, KIT_ALL, kit_canvas(), KIT_FIT_NONE, 0, 9999).w == 0, "bad scene");

    /* a layout's view equals the layout drawn at the screen, cut to it */
    KitLayout *l = NULL;
    CHECK(kit_layout_open("shop_menu", 3, &l) == 0, "open layout");
    if (l) {
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        box = kit_view_layout(&a, KIT_ALL, kit_canvas(), KIT_FIT_NONE, KIT_AT_BOTTOM_LEFT, l, NULL);
        kit_layout_draw(&b, box, box.x, box.y, l, NULL);
        CHECK(same(&a, &b, KIT_ALL) && painted(&a, KIT_ALL) > 0, "layout view");
        canvas_clear(&a, 0);
        box = kit_view_layout(&a, KIT_ALL, kit_canvas(), KIT_FIT_INTEGER, KIT_AT_CENTERED, l, NULL);
        CHECK(box.w == 256 && box.h == 192, "integer fit of a DS screen in 640 x 360 is 1x (%dx%d)", box.w, box.h);
        kit_layout_free(l);
    }

    /* scene commands for the asset modules equal the direct calls */
    char error[256];
    UiImage img;
    int ox, oy;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "image 300 80 scene 3\n", 0, error, sizeof error) == 0, "scene image: %s", error);
    kit_nc_scene_draw(&b, KIT_ALL, 3, 300, 80);
    CHECK(same(&a, &b, KIT_ALL) && painted(&a, KIT_ALL) == 256 * 256, "image scene = kit_nc_scene_draw");
    canvas_clear(&a, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "image 300 80 scene 3 screen\n", 0, error, sizeof error) == 0, "scene screen");
    CHECK(painted(&a, KIT_ALL) == 256 * 192 && same(&a, &b, (UiRect){300, 80, 256, 192}), "image scene screen keeps 192 rows");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "sprite 400 300 8 1 direction=2 palette=1 tick=5\n", 0, error, sizeof error) == 0, "sprite: %s", error);
    kit_sprite_draw(&b, KIT_ALL, 400, 300, 8, 1, 5, 1, KIT_SPRITE_DIRECTION(2), kit_paint());
    CHECK(same(&a, &b, KIT_ALL) && painted(&a, KIT_ALL) > 0, "sprite command = kit_sprite_draw");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "display 500 250 Law_Ihan tick=30\n", 0, error, sizeof error) == 0, "display: %s", error);
    CHECK(kit_display_open_name("Law_Ihan", "us", &d) == 0, "open Law_Ihan");
    kit_display_draw(&b, KIT_ALL, 500, 250, &d, 30, NULL);
    CHECK(same(&a, &b, KIT_ALL) && painted(&a, KIT_ALL) > 0, "display command = kit_display_draw");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "display 40 30 Law_Ihan fit=cover w=400 h=200 tick=30\n", 0, error, sizeof error) == 0, "display fit");
    kit_view_display(&b, KIT_ALL, (UiRect){40, 30, 400, 200}, KIT_FIT_COVER, KIT_AT_CENTERED, &d, 30, NULL);
    CHECK(same(&a, &b, KIT_ALL) && painted(&a, KIT_ALL) > 0, "display fit command = kit_view_display");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_scene_draw(&a, KIT_ALL, "image 10 10 frame 8 0 1\nimage 100 10 job 1\nimage 200 10 node 3\nimage 300 10 glyph 0x41 9\n"
                                      "image 10 100 ncsprite 0x10 0\nimage 100 100 tex worldmap/01.tex\nimage 10 200 area 1\n"
                                      "image 400 10 texture win_misk 1\n", 0, error, sizeof error) == 0, "image kinds: %s", error);
    CHECK(kit_sprite_frame_image(8, 0, 1, &img, &ox, &oy) == 0, "frame image");
    kit_image(&b, KIT_ALL, 10, 10, &img, kit_paint());
    CHECK(same(&a, &b, (UiRect){10, 10, img.w < 80 ? img.w : 80, img.h < 80 ? img.h : 80}), "image frame = the frame image");
    CHECK(kit_nc_job_label(1, &img) == 0, "job label");
    canvas_clear(&b, 0);
    kit_image(&b, KIT_ALL, 100, 10, &img, kit_paint());
    CHECK(same(&a, &b, (UiRect){100, 10, img.w, img.h}), "image job = the job label");
    canvas_clear(&a, 0);
    int failed = kit_scene_draw(&a, KIT_ALL, "image 0 0 scene 999\nimage 0 0 nothing 1\nimage 0 0 tex no/such.tex\nimage 0 0 cel x\n"
                                             "sprite 0 0 9999 0\nsprite 0 0\ndisplay 0 0 NoSuch\ndisplay 0 0 999\nimage 0 0 frame 8\n"
                                             "image 0 0 ncsprite 0x10\nimage 0 0 job x\ndisplay 0 0 Law_Ihan fit=cover w=0 h=0\n",
                                0, error, sizeof error);
    CHECK(failed == 12 && painted(&a, KIT_ALL) == 0, "bad asset commands fail and draw nothing (%d of 12)", failed);
}

int main(int argc, char **argv)
{
    if (argc < 4) {
        fprintf(stderr, "usage: kit_core_test ROM EXAMPLES_DIR OUT_DIR\n");
        return 2;
    }
    CHECK(!kit_ready(), "not ready before a ROM");
    canvas_clear(&a, 0);
    /* every primitive is safe before a ROM is open */
    kit_frame(&a, KIT_ALL, (UiRect){0, 0, 50, 50}, KIT_FRAME_FRAMED, NULL);
    kit_text_markup(&a, KIT_ALL, (UiRect){0, 0, 50, 16}, "x", NULL);
    CHECK(painted(&a, KIT_ALL) == 0, "nothing draws without a ROM");
    if (kit_open(argv[1]) != 0) {
        printf("FAIL: cannot open %s\n", argv[1]);
        return 1;
    }
    CHECK(kit_ready(), "ready");
    CHECK(kit_static(0x02000000, 4) != NULL && kit_static(0x01000000, 4) == NULL, "static data window");
    test_draw();
    test_anim();
    test_text();
    test_windows();
    test_layouts(argv[3]);
    test_widgets(argv[3]);
    test_scene(argv[2], argv[3]);
    test_widescreen(argv[3]);
    test_views();
    printf("%s: %d checks, %d failures\n", failures ? "FAIL" : "PASS", checks, failures);
    return failures ? 1 : 0;
}
