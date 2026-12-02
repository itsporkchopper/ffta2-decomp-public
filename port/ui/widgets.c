#include "widgets.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "card.h"
#include "font.h"
#include "motion.h"
#include "romfs.h"
#include "text.h"

static int ready = -1;
static UiDevice device = UI_DEVICE_KEYBOARD;
static UiPadLayout pad_layout = UI_PAD_DS;

int ui_kit_init(void)
{
    if (ready >= 0)
        return ready ? 0 : -1;
    const char *forced = getenv("FFTA2_UI_DEVICE");
    if (forced && ui_glyph_parse_device(forced, &device, &pad_layout) != 0)
        fprintf(stderr, "ui: FFTA2_UI_DEVICE %s: expected keyboard, ds, nintendo, xbox or playstation\n", forced);
    unsigned int size = 0;
    const unsigned char *rom = card_rom(&size);
    ready = rom && romfs_open(rom, size) == 0 && font_load() == 0;
    if (!ready)
        fprintf(stderr, "ui: the ROM's font or file system did not load; views are off\n");
    return ready ? 0 : -1;
}

int ui_kit_ready(void) { return ready > 0; }
void ui_set_device(UiDevice d) { device = d; }
UiDevice ui_device(void) { return device; }
void ui_set_pad_layout(UiPadLayout pad) { pad_layout = pad >= 0 && pad < UI_PAD_COUNT ? pad : UI_PAD_DS; }
UiPadLayout ui_pad_layout(void) { return pad_layout; }

/* Tinted copies of the framed-window skin. */
static const unsigned int tints[UI_PANEL_COUNT] = {
    [UI_PANEL_SHOP] = UI_RGBA(150, 62, 40, 216),
    [UI_PANEL_INFO] = UI_RGBA(40, 92, 160, 216),
    [UI_PANEL_DARK] = UI_RGBA(24, 20, 28, 200),
    [UI_PANEL_MODAL] = UI_RGBA(120, 50, 32, 240),
};
static unsigned int skin_px[UI_PANEL_COUNT][32 * 32];
static UiImage skins[UI_PANEL_COUNT];
static UiRect skin_src;
static int skin_border;

static const UiImage *skin(int tint)
{
    if (tint < 0 || tint >= UI_PANEL_COUNT)
        tint = UI_PANEL_DARK;
    if (skins[tint].px)
        return &skins[tint];
    UiImage base;
    if (art_window_skin(ART_WINDOW_FRAMED, &base, &skin_src, &skin_border) != 0 || base.w * base.h > 32 * 32)
        return NULL;
    unsigned int t = tints[tint];
    for (int i = 0; i < base.w * base.h; i++) {
        unsigned int p = base.px[i], out = 0;
        unsigned int a = (p >> 24) * (t >> 24) / 255;
        for (int s = 0; s < 24; s += 8)
            out |= (((p >> s) & 255) * ((t >> s) & 255) / 255 * (t >> 24) / 255) << s;
        skin_px[tint][i] = out | a << 24;
    }
    skins[tint] = (UiImage){base.w, base.h, skin_px[tint]};
    return &skins[tint];
}

void ui_panel(Canvas *c, UiRect r, int tint)
{
    const UiImage *s = skin(tint);
    if (s)
        canvas_nine(c, r, s, skin_src, skin_border);
    else
        canvas_fill(c, r, tints[tint < 0 || tint >= UI_PANEL_COUNT ? UI_PANEL_DARK : tint]);
}

void ui_bar(Canvas *c, UiRect r, unsigned int rgba)
{
    canvas_fill(c, r, rgba);
    canvas_fill(c, (UiRect){r.x, r.y + r.h - 1, r.w, 1}, UI_RGBA(0, 0, 0, 64));
}

enum { SELECT_SLIDE_FRAMES = 5 };

void ui_select_bar(Canvas *c, int key, UiRect r, unsigned int rgba)
{
    r.y = motion_track(key, r.y, SELECT_SLIDE_FRAMES);
    ui_bar(c, r, rgba);
}

int ui_text(Canvas *c, UiRect r, const unsigned char *encoded, int length, int align, int ink)
{
    if (!encoded || length <= 0 || !ui_kit_ready())
        return 0;
    /* stop at the first line end: these are single-line labels */
    int n = 0;
    while (n < length) {
        unsigned int b = encoded[n];
        if (b == 0)
            break;
        if ((b & 0xc0) == 0xc0) {
            unsigned int code = b & 0x1f;
            if (code == 0 || code == 1 || code == 8)
                break;
            n += 2;
            continue;
        }
        n++;
    }
    if (n > length)
        n = length;
    int w = font_measure(encoded, n);
    int x = align == UI_CENTER ? r.x + (r.w - w) / 2 : align == UI_RIGHT ? r.x + r.w - w : r.x;
    int y = r.y + (r.h - 16) / 2;
    font_draw(c, r, x, y, encoded, n, ink);
    return w;
}

int ui_message(Canvas *c, UiRect r, int message, int align, int ink)
{
    int length = 0;
    const unsigned char *m = text_message(message / 1000, message % 1000, &length);
    return ui_text(c, r, m, length, align, ink);
}

int ui_message_width(int message)
{
    int length = 0;
    const unsigned char *m = text_message(message / 1000, message % 1000, &length);
    return m && ui_kit_ready() ? font_measure(m, length) : 0;
}

int ui_ascii(Canvas *c, UiRect r, const char *ascii, int align, int ink)
{
    unsigned char buffer[128];
    int n = text_encode_ascii(ascii, buffer, sizeof buffer);
    return n > 0 ? ui_text(c, r, buffer, n, align, ink) : 0;
}

int ui_number(Canvas *c, UiRect r, long value, int align, int ink)
{
    char s[24];
    snprintf(s, sizeof s, "%ld", value);
    return ui_ascii(c, r, s, align, ink);
}

/* com_key cells (16x16) for UI_GLYPH_A..UI_GLYPH_DPAD_RIGHT */
static const unsigned char com_key_cells[][2] = {
    [UI_GLYPH_A] = {0, 144}, [UI_GLYPH_B] = {16, 144}, [UI_GLYPH_X] = {0, 128}, [UI_GLYPH_Y] = {16, 128},
    [UI_GLYPH_L] = {16, 80}, [UI_GLYPH_R] = {16, 48},
    [UI_GLYPH_DPAD_LEFT] = {0, 96}, [UI_GLYPH_DPAD_DOWN] = {16, 96},
    [UI_GLYPH_DPAD_UP] = {0, 112}, [UI_GLYPH_DPAD_RIGHT] = {16, 112},
};

void ui_glyph_ds(Canvas *c, int x, int y, UiGlyph glyph)
{
    UiImage keys;
    if (glyph < 0 || glyph > UI_GLYPH_DPAD_RIGHT || art_ui_texture("com_key", &keys) != 0)
        return;
    canvas_blit(c, (UiRect){0, 0, UI_W, UI_H}, x, y, &keys,
                (UiRect){com_key_cells[glyph][0], com_key_cells[glyph][1], 16, 16});
}

static int ascii_width(const char *ascii)
{
    unsigned char b[64];
    int n = ascii ? text_encode_ascii(ascii, b, sizeof b) : -1;
    return n > 0 && ui_kit_ready() ? font_measure(b, n) : 0;
}

/* A keycap (or a pad's Start/Select pill) with NAME, at least 16 wide; a
 * 16-wide cap is the one the hint bar has always drawn. */
static int keycap_width(const char *name)
{
    int w = ascii_width(name) + 6;
    return w < 16 ? 16 : w;
}

static int keycap(Canvas *c, int x, int y, const char *name)
{
    int w = keycap_width(name);
    canvas_fill(c, (UiRect){x + 1, y + 1, w - 2, 14}, UI_RGBA(236, 228, 208, 255));
    canvas_fill(c, (UiRect){x + 1, y + 14, w - 2, 1}, UI_RGBA(120, 110, 96, 255));
    canvas_fill(c, (UiRect){x, y + 2, 1, 12}, UI_RGBA(40, 32, 28, 255));
    canvas_fill(c, (UiRect){x + w - 1, y + 2, 1, 12}, UI_RGBA(40, 32, 28, 255));
    canvas_fill(c, (UiRect){x + 2, y, w - 4, 1}, UI_RGBA(40, 32, 28, 255));
    canvas_fill(c, (UiRect){x + 2, y + 15, w - 4, 1}, UI_RGBA(40, 32, 28, 255));
    ui_ascii(c, (UiRect){x + 1, y, w - 2, 16}, name, UI_CENTER, UI_INK_DIM);
    return w;
}

/* The game's lettered button (com_key A): its lightest and darkest opaque
 * colours, for face buttons the game has no art for. */
static void button_colours(unsigned int *light, unsigned int *dark)
{
    static unsigned int cached_light, cached_dark;
    static int done;
    if (!done) {
        UiImage keys;
        int lo = 1 << 30, hi = -1;
        cached_light = UI_RGBA(248, 248, 248, 255);
        cached_dark = UI_RGBA(24, 24, 24, 255);
        if (art_ui_texture("com_key", &keys) == 0)
            for (int y = 0; y < 16; y++)
                for (int x = 0; x < 16; x++) {
                    unsigned int p = keys.px[(com_key_cells[UI_GLYPH_A][1] + y) * keys.w + com_key_cells[UI_GLYPH_A][0] + x];
                    if (p >> 24 != 255)
                        continue;
                    int luma = (int)(p & 255) * 3 + (int)(p >> 8 & 255) * 6 + (int)(p >> 16 & 255);
                    if (luma < lo) lo = luma, cached_dark = p;
                    if (luma > hi) hi = luma, cached_light = p;
                }
        done = 1;
    }
    *light = cached_light;
    *dark = cached_dark;
}

static void dot(Canvas *c, int x, int y, unsigned int rgba) { canvas_fill(c, (UiRect){x, y, 1, 1}, rgba); }

/* A round face button with a PlayStation shape, 16x16, in the game's
 * button colours. */
static void shape_button(Canvas *c, int x, int y, UiGlyphShape shape)
{
    unsigned int light, dark;
    button_colours(&light, &dark);
    for (int py = 0; py < 16; py++)
        for (int px = 0; px < 16; px++) {
            int dx = 2 * px - 15, dy = 2 * py - 15, d = dx * dx + dy * dy; /* doubled, centre 7.5 */
            if (d <= 13 * 13)
                dot(c, x + px, y + py, light);
            else if (d <= 15 * 15)
                dot(c, x + px, y + py, dark);
        }
    switch (shape) {
    case UI_SHAPE_CROSS:
        for (int i = 0; i < 7; i++) {
            dot(c, x + 4 + i, y + 4 + i, dark), dot(c, x + 5 + i, y + 4 + i, dark);
            dot(c, x + 11 - i, y + 4 + i, dark), dot(c, x + 10 - i, y + 4 + i, dark);
        }
        break;
    case UI_SHAPE_CIRCLE:
        for (int py = 0; py < 16; py++)
            for (int px = 0; px < 16; px++) {
                int dx = 2 * px - 15, dy = 2 * py - 15, d = dx * dx + dy * dy;
                if (d >= 4 * 4 && d <= 8 * 8)
                    dot(c, x + px, y + py, dark);
            }
        break;
    case UI_SHAPE_SQUARE:
        canvas_fill(c, (UiRect){x + 4, y + 4, 8, 2}, dark);
        canvas_fill(c, (UiRect){x + 4, y + 10, 8, 2}, dark);
        canvas_fill(c, (UiRect){x + 4, y + 6, 2, 4}, dark);
        canvas_fill(c, (UiRect){x + 10, y + 6, 2, 4}, dark);
        break;
    case UI_SHAPE_TRIANGLE:
        for (int i = 0; i < 8; i++) {
            dot(c, x + 7 - i * 4 / 7, y + 4 + i, dark);
            dot(c, x + 8 + i * 4 / 7, y + 4 + i, dark);
        }
        canvas_fill(c, (UiRect){x + 3, y + 11, 10, 1}, dark);
        break;
    default:
        break;
    }
}

int ui_glyph_width(UiGlyph glyph)
{
    UiGlyphArt art = ui_glyph_art(device, pad_layout, glyph);
    return art.kind == UI_GLYPH_ART_KEYCAP ? keycap_width(art.label) : 16;
}

void ui_glyph(Canvas *c, int x, int y, UiGlyph glyph)
{
    UiGlyphArt art = ui_glyph_art(device, pad_layout, glyph);
    if (art.kind == UI_GLYPH_ART_KEYCAP)
        keycap(c, x, y, art.label);
    else if (art.kind == UI_GLYPH_ART_SHAPE)
        shape_button(c, x, y, art.shape);
    else
        ui_glyph_ds(c, x, y, art.cell);
}

int ui_hint_bar(Canvas *c, const UiHint *hints, int count, UiRect *hits)
{
    UiRect band = {0, UI_H - 16, UI_W, 16};
    canvas_fill(c, band, UI_RGBA(12, 10, 14, 200));
    canvas_fill(c, (UiRect){0, UI_H - 17, UI_W, 1}, UI_RGBA(255, 230, 180, 48));
    int x = UI_W - 8;
    /* The hint's glyph is the button; a game message used as its label may
     * carry the DS's own button icon (control code 11), which would show the
     * button twice, so labels here are measured and drawn without them. */
    FontInlineGraphic icons = font_inline_graphic();
    font_set_inline_graphic(NULL);
    /* right-aligned, last hint rightmost, as the DS puts Back bottom-right */
    for (int i = count - 1; i >= 0; i--) {
        int label = hints[i].message > 0 ? ui_message_width(hints[i].message) : 0;
        if (!label && hints[i].ascii)
            label = ascii_width(hints[i].ascii);
        int glyph = ui_glyph_width(hints[i].glyph);
        int w = glyph + 3 + label;
        x -= w;
        if (x < 8)
            break;
        ui_glyph(c, x, band.y, hints[i].glyph);
        UiRect text = {x + glyph + 3, band.y, label + 2, 16};
        if (hints[i].message > 0)
            ui_message(c, text, hints[i].message, UI_LEFT, UI_INK);
        else if (hints[i].ascii)
            ui_ascii(c, text, hints[i].ascii, UI_LEFT, UI_INK);
        if (hits)
            hits[i] = (UiRect){x, band.y, w, 16};
        x -= 12;
    }
    font_set_inline_graphic(icons);
    return count;
}

void ui_status_strip(Canvas *c, const UiStatus *s)
{
    UiRect band = {0, 0, UI_W, 16};
    canvas_fill(c, band, UI_RGBA(12, 10, 14, 200));
    canvas_fill(c, (UiRect){0, 16, UI_W, 1}, UI_RGBA(255, 230, 180, 48));
    UiRect title = {8, 0, 300, 16};
    if (s->title_message > 0)
        ui_message(c, title, s->title_message, UI_LEFT, UI_INK_HEADER);
    else if (s->title_ascii)
        ui_ascii(c, title, s->title_ascii, UI_LEFT, UI_INK_HEADER);
    if (s->gil >= 0) {
        UiRect gil = {UI_W - 108, 0, 100, 16};
        int w = ui_message(c, gil, 18014, UI_RIGHT, UI_INK_HEADER); /* "Gil" */
        ui_number(c, (UiRect){gil.x, 0, gil.w - w - 4, 16}, s->gil, UI_RIGHT, UI_INK);
    }
}
