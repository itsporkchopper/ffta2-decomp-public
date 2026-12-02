/* The game's font; see font.h. Mirrors tools/ffta2font.py (GlyphImages,
 * pixels, Font.width) and the layout rules in font.h. */
#include "font.h"

#include <stdlib.h>
#include <string.h>

#include "romfs.h"

static struct {
    unsigned char *image, *widths, *palette;
    unsigned int image_size, widths_size, palette_size;
    unsigned int count;         /* glyphs (UseMoji_image.bin u16 0) */
    unsigned int colours;       /* 16 * palette count */
} font;

static unsigned int le16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned int le32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

static void unload(void)
{
    free(font.image);
    free(font.widths);
    free(font.palette);
    memset(&font, 0, sizeof font);
}

/* The record of glyph byte B (Text_CopyEncodedGlyph.c:22-23), or NULL. */
static const unsigned char *record(unsigned int b)
{
    if (b == 0 || b > font.count)
        return NULL;
    return font.image + le32(font.image + 2 + 4 * (b - 1));
}

int font_load(void)
{
    unload();
    font.image = romfs_read("menu/font/UseMoji_image.bin", &font.image_size);
    font.widths = romfs_read("menu/font/FontWidthTable.bin", &font.widths_size);
    font.palette = romfs_read("menu/font/fontpalette.bin", &font.palette_size);
    if (!font.image || !font.widths || !font.palette || font.image_size < 2 || font.palette_size < 1)
        goto bad;
    /* GlyphImages: the offsets and every record inside the file */
    font.count = le16(font.image);
    if (2 + 4 * (unsigned long long)font.count > font.image_size)
        goto bad;
    for (unsigned int b = 1; b <= font.count; b++) {
        unsigned long long off = le32(font.image + 2 + 4 * (b - 1));
        if (off + 4 > font.image_size)
            goto bad;
        unsigned int size = font.image[off];
        if (size < 4 || off + size > font.image_size)
            goto bad;
    }
    /* fontpalette.bin: u8 count, count x 16 BGR555 (Text_InitFontResources.c:56-61) */
    font.colours = 16u * font.palette[0];
    if (1 + 2ull * font.colours > font.palette_size)
        goto bad;
    return 0;
bad:
    unload();
    return -1;
}

int font_glyph_width(unsigned int glyph)
{
    const unsigned char *r = record(glyph);
    if (!r)
        return 0;
    /* FontWidthTable.bin at the width index + 2 (MsgGroupEventMessageRuntime.c:509-510) */
    unsigned int i = le16(r + 2) + 2;
    return i < font.widths_size ? font.widths[i] : 0;
}

/* The 0x40-byte cell Text_CopyEncodedGlyph builds (.c:18-42): HIGH nibble
 * blank rows above, the record's rows, the rest blank; all blank for byte
 * 0 or both nibbles 0xf. */
static void glyph_cell(unsigned int b, unsigned char cell[64])
{
    memset(cell, 0, 64);
    const unsigned char *r = record(b);
    if (!r)
        return;
    unsigned int top = r[1] >> 4, bottom = r[1] & 15;
    if (top == 15 && bottom == 15)
        return;
    unsigned int pos = 4 * top, len = r[0] - 4u;
    if (pos >= 64)
        return;
    if (len > 64 - pos)
        len = 64 - pos;
    memcpy(cell + pos, r + 4, len);
}

typedef struct {
    const unsigned char *s;
    int n, i;
} Walk;

/* The next token of W: 1 and *GLYPH set for a glyph, 2 and *CODE, *ARG for
 * a control code, 0 at the end of the run (see font.h). */
static int next(Walk *w, unsigned int *glyph, unsigned int *code, unsigned int *arg)
{
    if (!w->s || w->i >= w->n || w->s[w->i] == 0)
        return 0;
    unsigned int b = w->s[w->i];
    if ((b & 0xc0) == 0xc0) {
        if (w->i + 1 >= w->n)
            return 0;
        *code = b & 0x1f;
        *arg = w->s[w->i + 1];
        w->i += 2;
        return 2;
    }
    *glyph = b;
    w->i++;
    return 1;
}

static FontInlineGraphic inline_graphic;

void font_set_inline_graphic(FontInlineGraphic hook) { inline_graphic = hook; }
FontInlineGraphic font_inline_graphic(void) { return inline_graphic; }

/* EventMessage_GetTokenAdvance for control codes (MsgGroupEventMessageRuntime.c:488-507):
 * 11 is Text_GetInlineGraphicWidth's, through the hook; 10 is 0 here (font.h). */
static int code_advance(unsigned int code, unsigned int arg)
{
    switch (code) {
    case 11: return inline_graphic ? inline_graphic(NULL, (UiRect){0, 0, 0, 0}, 0, 0, arg) : 0;
    case 12: return -(int)arg;
    case 13: return (int)arg;
    case 15: return arg == 0 ? 6 : 0;
    default: return 0;
    }
}

int font_measure(const unsigned char *encoded, int length)
{
    Walk w = {encoded, length, 0};
    unsigned int glyph = 0, code = 0, arg = 0;
    int best = 0, cur = 0, t;
    while ((t = next(&w, &glyph, &code, &arg)) != 0) {
        if (t == 1) {
            cur += font_glyph_width(glyph);
        } else if (code == 0 || code == 1) {
            if (cur > best)
                best = cur;
            cur = 0;
        } else if (code == 8) {
            if (cur + 12 > best)
                best = cur + 12;
            cur = 0;
        } else {
            cur += code_advance(code, arg);
        }
    }
    return cur > best ? cur : best;
}

int font_palette_count(void)
{
    return (int)(font.colours / 4);
}

int font_palette_colors(int palette, unsigned int rgba[4])
{
    rgba[0] = rgba[1] = rgba[2] = rgba[3] = 0;
    if (!font.image || palette < 0 || 4u * (unsigned int)palette + 3 >= font.colours)
        return -1;
    for (int v = 1; v < 4; v++)
        rgba[v] = ui_rgb555(le16(font.palette + 1 + 2 * (4 * palette + v)));
    return 0;
}

int font_draw(Canvas *canvas, UiRect clip, int x, int y, const unsigned char *encoded, int length, int palette)
{
    unsigned int rgba[4];
    if (font_palette_colors(palette, rgba) != 0)
        return font_measure(encoded, length);
    return font_draw_colors(canvas, clip, x, y, encoded, length, rgba);
}

int font_draw_colors(Canvas *canvas, UiRect clip, int x, int y, const unsigned char *encoded, int length,
                     const unsigned int rgba[4])
{
    int advance = font_measure(encoded, length);
    if (!canvas || !font.image || !rgba)
        return advance;
    UiRect c = ui_rect_intersect(clip, (UiRect){0, 0, UI_W, UI_H});
    if (c.w <= 0 || c.h <= 0)
        return advance;
    Walk w = {encoded, length, 0};
    unsigned int glyph = 0, code = 0, arg = 0;
    int pen = 0, line = 0, t;
    while ((t = next(&w, &glyph, &code, &arg)) != 0) {
        if (t == 2) {
            if (code == 0 || code == 1 || code == 8) {
                pen = 0;
                line++;
            } else if (code == 11 && inline_graphic) {
                pen += inline_graphic(canvas, c, x + pen, y + 16 * line, arg);
            } else {
                pen += code_advance(code, arg);
            }
            continue;
        }
        long long gx = (long long)x + pen, gy = (long long)y + 16LL * line;
        pen += font_glyph_width(glyph);
        if (gx + 16 <= c.x || gx >= c.x + c.w || gy + 16 <= c.y || gy >= c.y + c.h)
            continue;
        unsigned char cell[64];
        glyph_cell(glyph, cell);
        /* 4 bytes a row, bits 0-1 the leftmost pixel (Graphics_ConvertIndexedPixelData.c:30-41) */
        for (int row = 0; row < 16; row++) {
            long long py = gy + row;
            if (py < c.y || py >= c.y + c.h)
                continue;
            for (int col = 0; col < 16; col++) {
                long long px = gx + col;
                unsigned int v = (cell[row * 4 + col / 4] >> (2 * (col % 4))) & 3;
                if (v && rgba[v] >> 24 && px >= c.x && px < c.x + c.w)
                    canvas->px[py][px] = rgba[v];
            }
        }
    }
    return advance;
}
