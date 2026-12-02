#include "kit_widgets.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "art.h"
#include "font.h"
#include "kit.h"
#include "kit_anim.h"
#include "kit_screen.h"
#include "text.h"

/* ------------------------------------------------------------ helpers */

/* V clamped to int: positions are computed in long long, as callers may
 * pass any int, and a place that far out is off the canvas either way. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

/* A small fixed-size piece (a key cap, a button) at X, Y lies wholly off
 * the canvas: it draws nothing, and its edges would pass the int range. */
static int far_off(int x, int y)
{
    return x < -(1 << 24) || x > (1 << 24) || y < -(1 << 24) || y > (1 << 24);
}

static int encode(const char *markup, unsigned char *out, int capacity)
{
    int n = markup ? kit_text_encode(markup, out, capacity) : 0;
    return n > 0 ? n : 0;
}

static int markup_width(const char *markup, const KitTextStyle *style)
{
    unsigned char b[512];
    int n = encode(markup, b, sizeof b);
    return n ? kit_text_measure(b, n, 0, style).w : 0;
}

static int texture(const char *name, int palette, UiImage *img)
{
    if (palette > 0 && art_ui_texture_palette(name, palette, img) == 0)
        return 0;
    return art_ui_texture_palette(name, 0, img);
}

unsigned int kit_select_color(int alpha)
{
    return kit_rgba(236, 120, 64, alpha);
}

/* ------------------------------------------------------------ pictures */

int kit_sprite(Canvas *c, UiRect clip, int x, int y, const char *name, int rect, int palette, KitPaint paint)
{
    UiImage img;
    UiRect r;
    if (texture(name, palette, &img) != 0 || art_ui_texture_rect(name, rect, &r) != 0)
        return -1;
    if (c)
        kit_blit(c, clip, (UiRect){x, y, r.w, r.h}, &img, r, paint);
    return 0;
}

int kit_sprite_fit(Canvas *c, UiRect clip, UiRect dst, const char *name, int rect, int palette, KitPaint paint)
{
    UiImage img;
    UiRect r;
    if (texture(name, palette, &img) != 0 || art_ui_texture_rect(name, rect, &r) != 0)
        return -1;
    if (c)
        kit_blit(c, clip, dst, &img, r, paint);
    return 0;
}

int kit_three_slice(Canvas *c, UiRect clip, UiRect dst, const char *name, int rect, int palette, int left, int right,
                    int vertical, KitPaint paint)
{
    UiImage img;
    UiRect r;
    if (!c || texture(name, palette, &img) != 0 || art_ui_texture_rect(name, rect, &r) != 0)
        return -1;
    int extent = vertical ? r.h : r.w, room = vertical ? dst.h : dst.w;
    if (left < 0 || right < 0 || (long long)left + right > extent)
        return -1;
    if (left + right > room)
        left = room / 2, right = room - left;
    int mid = room - left - right;
    if (vertical) {
        kit_blit(c, clip, (UiRect){dst.x, dst.y, dst.w, left}, &img, (UiRect){r.x, r.y, r.w, left}, paint);
        if (mid > 0 && extent - left - right > 0)
            kit_blit(c, clip, (UiRect){dst.x, sat((long long)dst.y + left), dst.w, mid}, &img,
                     (UiRect){r.x, r.y + left, r.w, extent - left - right}, paint);
        kit_blit(c, clip, (UiRect){dst.x, sat((long long)dst.y + left + mid), dst.w, right}, &img,
                 (UiRect){r.x, r.y + r.h - right, r.w, right}, paint);
    } else {
        kit_blit(c, clip, (UiRect){dst.x, dst.y, left, dst.h}, &img, (UiRect){r.x, r.y, left, r.h}, paint);
        if (mid > 0 && extent - left - right > 0)
            kit_blit(c, clip, (UiRect){sat((long long)dst.x + left), dst.y, mid, dst.h}, &img,
                     (UiRect){r.x + left, r.y, extent - left - right, r.h}, paint);
        kit_blit(c, clip, (UiRect){sat((long long)dst.x + left + mid), dst.y, right, dst.h}, &img,
                 (UiRect){r.x + r.w - right, r.y, right, r.h}, paint);
    }
    return 0;
}

int kit_face(Canvas *c, UiRect clip, UiRect r, int face_id, int flip, int mode, KitPaint paint)
{
    UiImage img;
    int ax = 0, ay = 0;
    if (art_face(face_id, &img) != 0 || art_face_anchor(face_id, &ax, &ay) != 0)
        return -1;
    int x, y;
    if (mode == KIT_FACE_CENTER) {
        x = sat(r.x + ((long long)r.w - img.w) / 2), y = sat(r.y + ((long long)r.h - img.h) / 2);
    } else {
        x = sat((long long)r.x + r.w / 2 - (flip ? img.w - ax : ax)), y = sat((long long)r.y + r.h - ay);
    }
    if (flip)
        paint.flip ^= KIT_FLIP_X;
    if (c)
        kit_blit(c, ui_rect_intersect(clip, r), (UiRect){x, y, img.w, img.h}, &img, (UiRect){0, 0, img.w, img.h}, paint);
    return 0;
}

int kit_face_crop(Canvas *c, UiRect clip, int x, int y, int face_id, int w, int h, int top, KitPaint paint)
{
    UiImage img;
    if (face_id <= 0 || art_face(face_id, &img) != 0)
        return -1;
    if (!c || w <= 0 || h <= 0)
        return 0;
    /* in long long: W, H, TOP and X may be any int (view_party.c:192 sums them in int) */
    long long sx = ((long long)img.w - w) / 2, sy = top >= 0 ? top : (long long)img.h - KIT_FACE_EYE_ABOVE_BOTTOM - (long long)h * 2 / 5;
    long long dx = x, ww = w, hh = h;
    if (sy < 0)
        sy = 0;
    if (sx < 0) {
        dx -= sx;
        ww = img.w;
        sx = 0;
    }
    if (sy + hh > img.h)
        hh = img.h - sy;
    if (hh <= 0 || ww <= 0)
        return 0;
    UiRect src = {(int)sx, (int)sy, (int)ww, (int)hh}, dst = {sat(dx), y, (int)ww, (int)hh};
    kit_blit(c, ui_rect_intersect(clip, dst), dst, &img, src, paint);
    return 0;
}

int kit_unit_picture(Canvas *c, UiRect clip, int x, int y, int entry, unsigned int tick, KitPaint paint)
{
    UiImage img;
    if (art_unit_image(entry, kit_unit_frame(tick), &img) != 0 && art_unit_image(entry, 0, &img) != 0)
        return -1;
    if (c)
        kit_image(c, clip, x, y, &img, paint);
    return 0;
}

int kit_item_icon(Canvas *c, UiRect clip, int x, int y, int item_id, KitPaint paint)
{
    UiImage img;
    if (art_item_icon(item_id, &img) != 0)
        return -1;
    if (c)
        kit_image(c, clip, x, y, &img, paint);
    return 0;
}

int kit_item_row(Canvas *c, UiRect clip, UiRect r, int item_id, const KitTextStyle *style)
{
    KitTextStyle st = style ? *style : kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    long long x = r.x;
    if (kit_item_icon(c, ui_rect_intersect(clip, r), r.x, sat(r.y + ((long long)r.h - 16) / 2), item_id, kit_paint()) ==
        0)
        x += 18;
    st.align = KIT_LEFT;
    return kit_text_message(c, clip, (UiRect){sat(x), r.y, sat((long long)r.x + r.w - x), r.h},
                            item_id > INT_MAX - 11000 ? -1 : 11000 + item_id, &st)
        .w;
}

int kit_status_icon(Canvas *c, UiRect clip, int x, int y, int index, KitPaint paint)
{
    return kit_sprite(c, clip, x, y, "status_icon", index, 0, paint);
}

/* -------------------------------------------------------------- numbers */

static const struct {
    const char *texture;
    int base;
} digit_families[KIT_DIGITS_COUNT] = {
    [KIT_DIGITS_LARGE] = {"com_figure", 0},     [KIT_DIGITS_MEDIUM] = {"com_figure", 12},
    [KIT_DIGITS_SMALL] = {"com_figure", 24},    [KIT_DIGITS_PARTY] = {"Hensei_4bit", 13},
    [KIT_DIGITS_BATTLE] = {"bt_battle_status", 3}, [KIT_DIGITS_SAVE] = {"Save_Load", 33},
};

int kit_number(Canvas *c, UiRect clip, int x, int y, KitDigits family, long value, const KitNumber *n)
{
    if (family < 0 || family >= KIT_DIGITS_COUNT)
        return 0;
    static const KitNumber plain;
    if (!n)
        n = &plain;
    UiImage img;
    UiRect zero;
    const char *name = digit_families[family].texture;
    int base = digit_families[family].base;
    if (texture(name, n->palette, &img) != 0 || art_ui_texture_rect(name, base, &zero) != 0)
        return 0;
    char digits[24];
    if (value < 0)
        value = 0;
    snprintf(digits, sizeof digits, n->zero_pad ? "%0*ld" : "%*ld", n->min_digits > 0 ? n->min_digits : 1, value);
    /* in long long: SPACING may be any int */
    int count = (int)strlen(digits);
    long long step = (long long)zero.w + n->spacing, w = count * step - n->spacing, left = x;
    if (n->align == KIT_RIGHT)
        left -= w;
    else if (n->align == KIT_CENTER)
        left -= w / 2;
    KitPaint paint = n->paint.alpha || n->paint.tint ? n->paint : kit_paint();
    for (int i = 0; c && i < count; i++) {
        UiRect r;
        if (digits[i] == ' ' || art_ui_texture_rect(name, base + digits[i] - '0', &r) != 0)
            continue;
        kit_blit(c, clip, (UiRect){sat(left + i * step), y, r.w, r.h}, &img, r, paint);
    }
    return sat(w);
}

/* ------------------------------------------------------ bars and gauges */

void kit_select_bar(Canvas *c, UiRect clip, UiRect r, unsigned int rgba)
{
    kit_fill(c, clip, r, rgba);
    kit_fill(c, clip, (UiRect){r.x, sat((long long)r.y + r.h - 1), r.w, 1}, UI_RGBA(0, 0, 0, 60));
}

void kit_gauge(Canvas *c, UiRect clip, UiRect r, long value, long max, unsigned int fill, unsigned int track)
{
    kit_fill(c, clip, r, track);
    if (max <= 0 || value <= 0)
        return;
    if (value > max)
        value = max;
    int w = (int)(value * r.w / max);
    kit_fill(c, clip, (UiRect){r.x, r.y, w > 0 ? w : 1, r.h}, fill);
}

void kit_gauge_art(Canvas *c, UiRect clip, int x, int y, int w, int percent)
{
    UiImage frame, fill;
    UiRect cap, mid, bar;
    if (!c || texture("Hensei_4bit", 3, &frame) != 0 || texture("Hensei_4bit", 4, &fill) != 0 ||
        art_ui_texture_rect("Hensei_4bit", 3, &cap) != 0 || art_ui_texture_rect("Hensei_4bit", 4, &mid) != 0 ||
        art_ui_texture_rect("Hensei_4bit", 5, &bar) != 0)
        return;
    if (w <= 0)
        w = bar.w + 2 * cap.w;
    int inner = w - 2 * cap.w;
    if (inner < 0)
        inner = 0;
    KitPaint p = kit_paint();
    int body = sat((long long)x + cap.w);
    kit_blit(c, clip, (UiRect){x, y, cap.w, cap.h}, &frame, cap, p);
    kit_blit(c, clip, (UiRect){body, y, inner, mid.h}, &frame, mid, p);
    p.flip = KIT_FLIP_X;
    kit_blit(c, clip, (UiRect){sat((long long)x + cap.w + inner), y, cap.w, cap.h}, &frame, cap, p);
    if (percent <= 0)
        return;
    if (percent > 100)
        percent = 100;
    int shown = (int)((long long)inner * percent / 100);
    UiRect crop = ui_rect_intersect(clip, (UiRect){body, y, shown > 0 ? shown : 1, cap.h});
    kit_blit(c, crop, (UiRect){body, sat(y + ((long long)cap.h - bar.h) / 2), inner, bar.h}, &fill, bar, kit_paint());
}

void kit_forecast_bar(Canvas *c, UiRect clip, int x, int y, int percent)
{
    UiRect r;
    if (!c || art_ui_texture_rect("bt_win_gauge", 7, &r) != 0)
        return;
    if (percent < 0)
        percent = 0;
    if (percent > 100)
        percent = 100;
    int shown = r.w * percent / 100;
    if (percent > 0)
        kit_sprite(c, ui_rect_intersect(clip, (UiRect){x, y, shown > 0 ? shown : 1, r.h}), x, y, "bt_win_gauge", 7, 5,
                   kit_paint());
}

void kit_vertical_gauge(Canvas *c, UiRect clip, int x, int y, int percent, int palette)
{
    UiRect r;
    if (!c || art_ui_texture_rect("bt_win_gauge", 2, &r) != 0)
        return;
    kit_sprite(c, clip, x, y, "bt_win_gauge", 3, palette, kit_paint());
    if (percent <= 0)
        return;
    if (percent > 100)
        percent = 100;
    int shown = r.h * percent / 100;
    if (shown < 1)
        shown = 1;
    kit_sprite(c, ui_rect_intersect(clip, (UiRect){x, sat((long long)y + r.h - shown), r.w, shown}), x, y,
               "bt_win_gauge", 2, palette, kit_paint());
}

/* -------------------------------------------------------------- cursors */

static void sword(Canvas *c, UiRect clip, int tip_x, int tip_y, int bob)
{
    UiRect r;
    if (art_ui_texture_rect("com_swordcursor", 0, &r) == 0)
        kit_sprite(c, clip, sat((long long)tip_x - r.w / 2), sat((long long)tip_y - r.h - bob), "com_swordcursor", 0, 0,
                   kit_paint());
}

void kit_sword_cursor(Canvas *c, UiRect clip, int tip_x, int tip_y, unsigned int tick)
{
    sword(c, clip, tip_x, tip_y, kit_cursor_bob(tick));
}

void kit_grid_cursor(Canvas *c, UiRect clip, int tip_x, int tip_y, unsigned int tick)
{
    sword(c, clip, tip_x, tip_y, kit_grid_cursor_bob(tick));
}

void kit_scroll_arrow(Canvas *c, UiRect clip, int x, int y, int down)
{
    KitPaint p = kit_paint();
    p.flip = down ? KIT_FLIP_Y : 0;
    kit_sprite(c, clip, x, y, "com_figure", 0x26, 0, p);
}

void kit_page_arrow(Canvas *c, UiRect clip, int x, int y, int left)
{
    KitPaint p = kit_paint();
    p.flip = left ? KIT_FLIP_X : 0;
    kit_sprite(c, clip, x, y, "com_signal", 0, 0, p);
}

/* ---------------------------------------------------------- buttons */

/* com_key rects for UI_GLYPH_A..UI_GLYPH_DPAD_RIGHT (the 16x16 cells
 * port/ui/widgets.c draws). */
static const unsigned char key_cell[][2] = {
    [UI_GLYPH_A] = {0, 144}, [UI_GLYPH_B] = {16, 144}, [UI_GLYPH_X] = {0, 128}, [UI_GLYPH_Y] = {16, 128},
    [UI_GLYPH_L] = {16, 80}, [UI_GLYPH_R] = {16, 48},
    [UI_GLYPH_DPAD_LEFT] = {0, 96}, [UI_GLYPH_DPAD_DOWN] = {16, 96},
    [UI_GLYPH_DPAD_UP] = {0, 112}, [UI_GLYPH_DPAD_RIGHT] = {16, 112},
};

static int ascii_width(const char *ascii)
{
    unsigned char b[64];
    int n = ascii ? text_encode_ascii(ascii, b, sizeof b) : -1;
    return n > 0 ? font_measure(b, n) : 0;
}

int kit_keycap(Canvas *c, UiRect clip, int x, int y, const char *label)
{
    int w = ascii_width(label) + 6;
    if (w < 16)
        w = 16;
    if (!c || far_off(x, y))
        return w;
    unsigned int edge = UI_RGBA(40, 32, 28, 255);
    kit_fill(c, clip, (UiRect){x + 1, y + 1, w - 2, 14}, UI_RGBA(236, 228, 208, 255));
    kit_fill(c, clip, (UiRect){x + 1, y + 14, w - 2, 1}, UI_RGBA(120, 110, 96, 255));
    kit_fill(c, clip, (UiRect){x, y + 2, 1, 12}, edge);
    kit_fill(c, clip, (UiRect){x + w - 1, y + 2, 1, 12}, edge);
    kit_fill(c, clip, (UiRect){x + 2, y, w - 4, 1}, edge);
    kit_fill(c, clip, (UiRect){x + 2, y + 15, w - 4, 1}, edge);
    unsigned char b[64];
    int n = label ? text_encode_ascii(label, b, sizeof b) : 0;
    /* the letter's face dark, its outline the cap's own colour */
    unsigned int ink[4] = {0, UI_RGBA(236, 228, 208, 255), UI_RGBA(236, 228, 208, 255), edge};
    KitTextStyle st = kit_text_style(KIT_INK_DEFAULT, KIT_CENTER);
    st.colors = ink;
    if (n > 0)
        kit_text_draw(c, clip, (UiRect){x + 1, y, w - 2, 16}, b, n, &st);
    return w;
}

int kit_button_colors(unsigned int *light, unsigned int *dark)
{
    /* sampled once per ROM opened (kit_open_count), so a later open with
     * other art is sampled again */
    static unsigned int cached_light, cached_dark, sampled_for;
    static int sampled, from_art;
    unsigned int opened = kit_open_count();
    if (!sampled || sampled_for != opened) {
        UiImage keys;
        int lo = INT_MAX, hi = -1, cx = key_cell[UI_GLYPH_A][0], cy = key_cell[UI_GLYPH_A][1];
        cached_light = UI_RGBA(248, 248, 248, 255);
        cached_dark = UI_RGBA(24, 24, 24, 255);
        from_art = 0;
        if (art_ui_texture("com_key", &keys) == 0 && keys.px && keys.w >= cx + 16 && keys.h >= cy + 16)
            for (int y = 0; y < 16; y++)
                for (int x = 0; x < 16; x++) {
                    unsigned int p = keys.px[(cy + y) * keys.w + cx + x];
                    if (p >> 24 != 255)
                        continue;
                    int luma = (int)(p & 255) * 3 + (int)(p >> 8 & 255) * 6 + (int)(p >> 16 & 255);
                    if (luma < lo)
                        lo = luma, cached_dark = p;
                    if (luma > hi)
                        hi = luma, cached_light = p;
                    from_art = 1;
                }
        sampled = 1, sampled_for = opened;
    }
    if (light)
        *light = cached_light;
    if (dark)
        *dark = cached_dark;
    return from_art ? 0 : -1;
}

static void shape_button(Canvas *c, UiRect clip, int x, int y, UiGlyphShape shape)
{
    unsigned int light, dark;
    kit_button_colors(&light, &dark);
    for (int py = 0; py < 16; py++)
        for (int px = 0; px < 16; px++) {
            int dx = 2 * px - 15, dy = 2 * py - 15, d = dx * dx + dy * dy;
            if (d <= 15 * 15)
                kit_fill(c, clip, (UiRect){x + px, y + py, 1, 1}, d <= 13 * 13 ? light : dark);
            if (shape == UI_SHAPE_CIRCLE && d >= 4 * 4 && d <= 8 * 8)
                kit_fill(c, clip, (UiRect){x + px, y + py, 1, 1}, dark);
        }
    switch (shape) {
    case UI_SHAPE_CROSS:
        kit_line(c, clip, x + 4, y + 4, x + 11, y + 11, dark);
        kit_line(c, clip, x + 11, y + 4, x + 4, y + 11, dark);
        break;
    case UI_SHAPE_SQUARE:
        kit_outline(c, clip, (UiRect){x + 4, y + 4, 8, 8}, 1, dark);
        break;
    case UI_SHAPE_TRIANGLE:
        kit_line(c, clip, x + 7, y + 4, x + 3, y + 11, dark);
        kit_line(c, clip, x + 8, y + 4, x + 12, y + 11, dark);
        kit_fill(c, clip, (UiRect){x + 3, y + 11, 10, 1}, dark);
        break;
    default:
        break;
    }
}

int kit_button(Canvas *c, UiRect clip, int x, int y, UiGlyph glyph, UiDevice device, UiPadLayout pad)
{
    UiGlyphArt art = ui_glyph_art(device, pad, glyph);
    if (art.kind == UI_GLYPH_ART_KEYCAP)
        return kit_keycap(c, clip, x, y, art.label);
    if (!c || far_off(x, y))
        return 16;
    if (art.kind == UI_GLYPH_ART_SHAPE) {
        shape_button(c, clip, x, y, art.shape);
    } else if (art.cell >= 0 && art.cell <= UI_GLYPH_DPAD_RIGHT) {
        UiImage keys;
        if (art_ui_texture("com_key", &keys) == 0)
            kit_blit(c, clip, (UiRect){x, y, 16, 16}, &keys,
                     (UiRect){key_cell[art.cell][0], key_cell[art.cell][1], 16, 16}, kit_paint());
    }
    return 16;
}

void kit_band(Canvas *c, UiRect clip, UiRect band, unsigned int rgba, int line_below)
{
    kit_fill(c, clip, band, rgba ? rgba : UI_RGBA(16, 14, 20, 208));
    kit_fill(c, clip, (UiRect){band.x, line_below ? sat((long long)band.y + band.h - 1) : band.y, band.w, 1},
             UI_RGBA(0, 0, 0, 120));
}

void kit_hint_bar(Canvas *c, UiRect clip, UiRect band, const KitHint *hints, int count, const KitHints *o,
                  UiRect *hits)
{
    static const KitHints plain = {UI_DEVICE_GAMEPAD, UI_PAD_DS, 0, KIT_INK_DEFAULT, KIT_RIGHT};
    if (!o)
        o = &plain;
    kit_band(c, clip, band, o->band, 0);
    KitTextStyle st = kit_text_style(o->ink, KIT_LEFT);
    /* the hint draws its button; a label's own button icon (a game message
     * may carry one, code 11) would show it twice, so labels are measured
     * and drawn without inline graphics (port/ui widgets.c:295-299) */
    st.no_inline = 1;
    int total = 0, widths[32];
    if (count > 32)
        count = 32;
    for (int i = 0; i < count; i++) {
        widths[i] = kit_button(NULL, clip, 0, 0, hints[i].glyph, o->device, o->pad) + 3 +
                    markup_width(hints[i].label, &st) + 10;
        total += widths[i];
    }
    long long x = o->align == KIT_LEFT ? (long long)band.x + 6 : (long long)band.x + band.w - total;
    int y = sat(band.y + ((long long)band.h - 16) / 2);
    for (int i = 0; i < count; i++) {
        int g = kit_button(c, clip, sat(x), y, hints[i].glyph, o->device, o->pad);
        kit_text_markup(c, clip, (UiRect){sat(x + g + 3), y, widths[i], 16}, hints[i].label, &st);
        if (hits)
            hits[i] = (UiRect){sat(x), band.y, widths[i] - 6, band.h};
        x += widths[i];
    }
}

void kit_status_strip(Canvas *c, UiRect clip, UiRect band, const KitStatus *s)
{
    kit_fill(c, clip, band, UI_RGBA(12, 10, 14, 200));
    kit_fill(c, clip, (UiRect){band.x, sat((long long)band.y + band.h), band.w, 1}, UI_RGBA(255, 230, 180, 48));
    if (!s)
        return;
    int money = s->gil >= 0;
    long long title_w = (long long)band.w - 16 - (money ? 108 : 0);
    UiRect title = {sat((long long)band.x + 8), band.y, sat(title_w < 0 ? 0 : title_w), band.h};
    KitTextStyle head = kit_text_style(s->title_ink, KIT_LEFT);
    if (s->title_message > 0)
        kit_text_message(c, clip, title, s->title_message, &head);
    else if (s->title)
        kit_text_markup(c, clip, title, s->title, &head);
    if (!money)
        return;
    UiRect gil = {sat((long long)band.x + band.w - 108), band.y, 100, band.h};
    head.align = KIT_RIGHT;
    int w = kit_text_message(c, clip, gil, 18014, &head).w; /* "Gil" */
    KitTextStyle value = kit_text_style(s->value_ink, KIT_RIGHT);
    kit_text_format(c, clip, (UiRect){gil.x, gil.y, gil.w - w - 4, gil.h}, &value, "%ld", s->gil);
}

/* -------------------------------------------------------- small pieces */

void kit_label_value(Canvas *c, UiRect clip, UiRect r, const char *label, const char *value, int label_ink,
                     int value_ink)
{
    KitTextStyle l = kit_text_style(label_ink, KIT_LEFT), v = kit_text_style(value_ink, KIT_RIGHT);
    if (label)
        kit_text_markup(c, clip, r, label, &l);
    if (value)
        kit_text_markup(c, clip, r, value, &v);
}

void kit_divider(Canvas *c, UiRect clip, int x, int y, int w, unsigned int rgba)
{
    kit_fill(c, clip, (UiRect){x, y, w, 1}, rgba);
}

int kit_text_tabs(Canvas *c, UiRect clip, UiRect r, const char *const *labels, int count, int selected, UiRect *hits)
{
    long long x = r.x;
    for (int i = 0; i < count; i++) {
        KitTextStyle st = kit_text_style(i == selected ? KIT_INK_SELECTED : KIT_INK_DEFAULT, KIT_CENTER);
        int w = markup_width(labels[i], &st) + 16;
        UiRect tab = {sat(x), r.y, w, r.h};
        if (i == selected)
            kit_select_bar(c, clip, tab, kit_select_color(220));
        kit_text_markup(c, clip, tab, labels[i], &st);
        if (hits)
            hits[i] = tab;
        x += w + 2;
    }
    return sat(x - r.x);
}

void kit_page_count(Canvas *c, UiRect clip, UiRect r, int page, int pages, int ink)
{
    KitTextStyle st = kit_text_style(ink, KIT_RIGHT);
    kit_text_format(c, clip, r, &st, "%d/%d", page, pages);
}

/* ------------------------------------------------------------ windows */

UiRect kit_message_window(Canvas *c, UiRect clip, UiRect area, const unsigned char *text, int length,
                          const KitMessage *m)
{
    static const KitMessage plain = {0, 0, 0, -1, 0, 0, 0, -1, 0};
    if (!m)
        m = &plain;
    int right = m->placement & 1, bottom = m->placement & 2;
    int w = m->width > 0 ? m->width : area.w;
    if (w < KIT_MESSAGE_MIN_W)
        w = KIT_MESSAGE_MIN_W;
    int x = sat(right ? (long long)area.x + area.w - w : area.x);
    int y = sat(bottom ? (long long)area.y + area.h - KIT_MESSAGE_H : area.y);
    if (m->slide >= 0)
        x = kit_slide_in(m->slide, x, w, right, area, 0x18, 0); /* the game's speed, from AREA's edge */
    UiRect win = {x, y, w, KIT_MESSAGE_H};
    kit_message_frame(c, clip, x, y, w, right, NULL);
    int inset = right ? 0x14 : m->face ? 0x40 : 8, tx = sat((long long)x + inset);
    if (m->face) {
        /* the picture may stand taller than the window */
        int above = sat((long long)y - 64);
        UiRect slot = right ? (UiRect){sat((long long)x + w - 0x40), above, 0x40, KIT_MESSAGE_H + 64}
                            : (UiRect){x, above, 0x40, KIT_MESSAGE_H + 64};
        kit_face(c, clip, slot, m->face, m->face_flip, KIT_FACE_BOTTOM, kit_paint());
    }
    KitTextStyle st = kit_text_style(KIT_INK_MESSAGE, KIT_LEFT);
    st.valign = KIT_TOP;
    st.wrap = 1;
    st.max_lines = 3;
    st.reveal = m->reveal;
    st.page = m->page;
    st.tick = m->tick;
    int tw = w - inset - (right && m->face ? 0x40 : 0) - (right ? 8 : 0x1c);
    if (text && length > 0)
        kit_text_draw(c, clip, (UiRect){tx, sat((long long)y + 7), tw > 0 ? tw : 0, 48}, text, length, &st);
    if (m->more)
        kit_more_marker_draw(c, clip, x, y, w, m->face != 0, right, m->tick);
    return win;
}

UiRect kit_message_window_markup(Canvas *c, UiRect clip, UiRect area, const char *markup, const KitMessage *m)
{
    unsigned char b[1024];
    int n = encode(markup, b, sizeof b);
    return kit_message_window(c, clip, area, b, n, m);
}

/* textwin.c:21: rows 16 apart, 12 in from the sides and 8 from the top */
enum { DIALOGUE_ROW = 16, DIALOGUE_PAD_X = 12, DIALOGUE_PAD_Y = 8 };

static KitTextStyle dialogue_style(const KitDialogue *d)
{
    KitTextStyle st = kit_text_style(d->ink, KIT_LEFT);
    st.valign = KIT_TOP;
    st.wrap = 1;
    st.pitch = DIALOGUE_ROW;
    st.reveal = d->reveal;
    st.page = d->page;
    st.tick = d->tick;
    return st;
}

UiRect kit_dialogue_layout(UiRect area, const unsigned char *text, int length, const KitDialogue *d, UiRect *face)
{
    KitDialogue plain = kit_dialogue_default();
    if (!d)
        d = &plain;
    UiImage img;
    int has_face = d->face > 0 && art_face(d->face, &img) == 0;
    long long fw = has_face ? (long long)img.w + 4 : 0;
    long long bw = d->width > 0 ? d->width : 448;
    if (bw > (long long)area.w - 16 - fw)
        bw = (long long)area.w - 16 - fw;
    if (bw < 0)
        bw = 0;
    KitTextStyle st = dialogue_style(d);
    int lines = text && length > 0 ? kit_text_measure(text, length, sat(bw - 2 * DIALOGUE_PAD_X), &st).lines : 0;
    if (lines < 3)
        lines = 3; /* the game's message window holds three rows (textwin.c:269-270) */
    long long h = (long long)lines * DIALOGUE_ROW + 2 * DIALOGUE_PAD_Y;
    if (h > (long long)area.h - 8)
        h = (long long)area.h - 8;
    if (h < 0)
        h = 0;
    long long x = area.x + ((long long)area.w - bw - fw) / 2 + (has_face && !d->face_right ? fw : 0);
    UiRect box = {sat(x), sat((long long)area.y + area.h - h - 8), (int)bw, (int)h};
    if (face) {
        *face = (UiRect){0, 0, 0, 0};
        if (has_face)
            *face = (UiRect){sat(d->face_right ? (long long)box.x + box.w + 4 : (long long)box.x - 4 - img.w),
                             sat((long long)box.y + box.h - img.h), img.w, img.h};
    }
    return box;
}

UiRect kit_dialogue(Canvas *c, UiRect clip, UiRect area, const unsigned char *text, int length, const KitDialogue *d)
{
    KitDialogue plain = kit_dialogue_default();
    if (!d)
        d = &plain;
    UiRect face, box = kit_dialogue_layout(area, text, length, d, &face);
    clip = ui_rect_intersect(clip, area);
    if (!c || clip.w <= 0 || clip.h <= 0 || box.w <= 0 || box.h <= 0)
        return box;
    kit_frame(c, clip, box, d->style, &d->frame);
    if (face.w > 0)
        kit_face(c, clip, face, d->face, d->face_flip, KIT_FACE_CENTER, kit_paint());
    UiRect inner = ui_rect_intersect(kit_inset(box, 4), clip);
    if (inner.w <= 0 || inner.h <= 0)
        return box;
    KitTextStyle st = dialogue_style(d);
    if (text && length > 0)
        kit_text_draw(c, inner,
                      (UiRect){sat((long long)box.x + DIALOGUE_PAD_X), sat((long long)box.y + DIALOGUE_PAD_Y),
                               sat((long long)box.w - 2 * DIALOGUE_PAD_X), sat((long long)box.h - 2 * DIALOGUE_PAD_Y)},
                      text, length, &st);
    if (d->more)
        kit_more_marker_at(c, inner, sat((long long)box.x + box.w - 16), sat((long long)box.y + box.h - DIALOGUE_PAD_Y - 6),
                           d->tick);
    return box;
}

UiRect kit_dialogue_markup(Canvas *c, UiRect clip, UiRect area, const char *markup, const KitDialogue *d)
{
    unsigned char b[1024];
    int n = encode(markup, b, sizeof b);
    return kit_dialogue(c, clip, area, b, n, d);
}

void kit_text_box_in(Canvas *c, UiRect clip, UiRect r, const unsigned char *text, int length, const KitBox *box)
{
    KitBox b = box ? *box : kit_box_default();
    if (b.modal)
        kit_screen_dim(c, clip, KIT_ALL, 16);
    if (b.open >= 0) {
        /* closed at tick 0; the text appears once it is fully open */
        b.frame.scale = kit_window_scale(b.open, 0);
        if (b.frame.scale <= 0)
            return;
    }
    kit_frame(c, clip, r, b.style, &b.frame);
    if (b.frame.scale > 0 && b.frame.scale < 0x1000)
        return;
    KitTextStyle st = kit_text_style(b.ink, b.centered ? KIT_CENTER : KIT_LEFT);
    st.valign = KIT_TOP;
    st.reveal = b.reveal;
    st.page = b.page;
    st.tick = b.tick;
    int top = b.frame.title > 1 ? 13 : 4;
    if (text && length > 0)
        kit_text_draw(c, clip,
                      (UiRect){sat((long long)r.x + 8), sat((long long)r.y + top), sat((long long)r.w - 16),
                               sat((long long)r.h - top - 4)},
                      text, length, &st);
}

UiRect kit_text_box(Canvas *c, UiRect clip, UiRect area, const unsigned char *text, int length, const KitBox *box)
{
    KitTextStyle st = kit_text_style(box ? box->ink : 0, KIT_LEFT);
    KitTextInfo info = kit_text_measure(text, length, 0, &st);
    int top = box && box->frame.title > 1 ? 13 : 4;
    int w = info.w + 16, h = 16 * (info.lines > 0 ? info.lines : 1) + top + 4;
    UiRect r = {sat(area.x + ((long long)area.w - w) / 2), sat(area.y + ((long long)area.h - h) / 2), w, h};
    kit_text_box_in(c, clip, r, text, length, box);
    return r;
}

UiRect kit_text_box_markup(Canvas *c, UiRect clip, UiRect area, const char *markup, const KitBox *box)
{
    unsigned char b[1024];
    int n = encode(markup, b, sizeof b);
    return kit_text_box(c, clip, area, b, n, box);
}

UiRect kit_list_window_size(const KitRow *rows, int count, int visible, KitFrameStyle style)
{
    KitTextStyle st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    int w = 0, bw = 0, bh = 0;
    for (int i = 0; i < count; i++) {
        int row = markup_width(rows[i].label, &st) + (rows[i].item_icon >= 0 ? 18 : 0);
        if (rows[i].value)
            row += 12 + markup_width(rows[i].value, &st);
        if (row > w)
            w = row;
    }
    kit_frame_border(style, &bw, &bh);
    if (visible <= 0 || visible > count)
        visible = count;
    return (UiRect){0, 0, w + 20 + 12 + (visible < count ? 10 : 0), 16 * visible + 8};
}

void kit_list_window(Canvas *c, UiRect clip, UiRect r, const KitRow *rows, int count, const KitList *list)
{
    KitList l = list ? *list : kit_list_default();
    if (l.modal)
        kit_screen_dim(c, clip, KIT_ALL, 16);
    kit_frame(c, clip, r, l.style, &l.frame);
    /* rows are placed in long long: R and ROW_H may be any int */
    int row_h = l.row_h > 0 ? l.row_h : 16;
    long long top = (long long)r.y + 4;
    if (l.header == 1) {
        UiRect strip, corner;
        kit_list_header_strip(c, clip, r, &l.frame);
        if (art_ui_texture_rect("win_sys_2_1", 0, &strip) == 0 && art_ui_texture_rect("win_sys_2", 0, &corner) == 0)
            top = (long long)r.y + corner.h + strip.h;
    } else if (l.header == 2) {
        UiRect head;
        kit_list_header_signal(c, clip, r, &l.frame);
        if (art_ui_texture_rect("com_signal", 6, &head) == 0)
            top += head.h;
    }
    long long room = ((long long)r.y + r.h - 4 - top) / row_h;
    /* a window too short for one row shows none (as before: no row was
     * drawn and the scrollbar had no height) */
    int fit = room < 0 ? 0 : (int)room;
    int visible = l.visible > 0 && l.visible < fit ? l.visible : fit;
    int bar = l.scrollbar && count > visible;
    if (l.first > (long long)count - visible)
        l.first = sat((long long)count - visible);
    if (l.first < 0)
        l.first = 0;
    for (int i = 0; l.hits && i < count; i++)
        l.hits[i] = (UiRect){0, 0, 0, 0};
    for (int i = l.first; i < count && i < l.first + visible; i++) {
        int y = sat(top + (long long)(i - l.first) * row_h), x = sat((long long)r.x + 18);
        UiRect row = {sat((long long)r.x + 4), y, sat((long long)r.w - 8 - (bar ? 10 : 0)), row_h};
        int mid = sat(y + ((long long)row_h - 16) / 2);
        if (l.hits)
            l.hits[i] = row;
        kit_choice_indicator(c, clip, x, mid, i == l.selected, rows[i].disabled, l.frame.palette);
        x = sat((long long)x + 2);
        KitTextStyle st = kit_text_style(i == l.selected ? KIT_INK_SELECTED : KIT_INK_DEFAULT, KIT_LEFT);
        /* a disabled row: the block's outline with a grey face (values 1 and
         * 2 are a glyph's outline, 3 its face, in every block but 2, 3, 8) */
        unsigned int grey[4];
        if (rows[i].disabled && font_palette_colors(st.ink, grey) == 0) {
            grey[3] = UI_RGBA(132, 132, 132, 255);
            st.colors = grey;
        }
        if (rows[i].item_icon >= 0 && kit_item_icon(c, clip, x, mid, rows[i].item_icon, kit_paint()) == 0)
            x = sat((long long)x + 18);
        long long end = (long long)row.x + row.w;
        kit_text_markup(c, clip, (UiRect){x, y, sat(end - x), row_h}, rows[i].label, &st);
        if (rows[i].value) {
            KitTextStyle v = kit_text_style(KIT_INK_LIST_EXTRA, KIT_RIGHT);
            kit_text_markup(c, clip, (UiRect){x, y, sat(end - x - 4), row_h}, rows[i].value, &v);
        }
    }
    if (bar)
        kit_scrollbar(c, clip, sat((long long)r.x + r.w - 13), sat(top), sat((long long)visible * row_h), visible, count,
                      l.first, 0x2e, 0x2f);
}
