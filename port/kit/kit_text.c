#include "kit_text.h"

#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "font.h"
#include "kit.h"
#include "kit_anim.h"
#include "kit_draw.h"
#include "text.h"

/* V clamped to int: placement is computed in long long, as the box and
 * the pitch may be any int; a place that far out is off the canvas. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

/* ------------------------------------------------- inline graphics */

enum {
    RECT_INDICES = 0x0211c338,  /* gUiInlineGraphicRectIndices, 28 bytes */
    PALETTES = 0x0211c354,      /* gUiInlineGraphicPaletteIndexStorage, 28 bytes after it */
    TEXTURE_NAME = 0x0211c370,  /* gTextInlineGraphicsLoadTextureName */
};

static const char *inline_texture(void)
{
    const char *name = kit_static_string(TEXTURE_NAME);
    return name ? name : "com_key";
}

int kit_inline_graphic(Canvas *c, UiRect clip, int x, int y, unsigned int id, unsigned int tick,
                       const int *item_icons)
{
    if (id >= KIT_INLINE_GRAPHICS)
        return 0;
    if (id == 10 || id == 11) {
        /* a 16x16 item icon from its own texture (UiInlineGraphic_DrawQuad,
         * TextEncodingAndInlineGraphics.c:772-783); Text_GetInlineGraphicWidth
         * still measures it by rect 0 of the texture (:833-839) */
        UiRect rect;
        int w = art_ui_texture_rect(inline_texture(), 0, &rect) == 0 ? rect.w : 16;
        UiImage icon;
        if (c && item_icons && item_icons[id - 10] >= 0 && art_item_icon(item_icons[id - 10], &icon) == 0)
            kit_image(c, clip, x, y, &icon, kit_paint());
        return w;
    }
    const unsigned char *rects = kit_static(RECT_INDICES, 56), *palettes = kit_static(PALETTES, 28);
    if (!rects || !palettes)
        return 0;
    /* ids 0x19-0x1b step through three rects, reading on into the palette
     * table as the game does (:784-790; UiInlineGraphicLookupTables.c:3) */
    unsigned int index = id >= 0x19 && id <= 0x1b ? (id + (unsigned int)kit_inline_step(tick)) & 0xff : id;
    UiRect rect, still;
    const char *name = inline_texture();
    if (index >= 56 || art_ui_texture_rect(name, rects[index], &rect) != 0 ||
        art_ui_texture_rect(name, rects[id], &still) != 0)
        return 0;
    UiImage image;
    if (c && art_ui_texture_palette(name, palettes[id], &image) == 0)
        kit_blit(c, clip, (UiRect){x, y, rect.w, rect.h}, &image, rect, kit_paint());
    return still.w; /* the advance is the id's own rect (Text_GetInlineGraphicWidth) */
}

static int font_hook(Canvas *canvas, UiRect clip, int x, int y, unsigned int id)
{
    return kit_inline_graphic(canvas, clip, x, y, id, 0, NULL);
}

void kit_text_install_inline_graphics(void)
{
    font_set_inline_graphic(font_hook);
}

/* ---------------------------------------------------------- layout */

enum { MAX_UNITS = 1024, MAX_LINES = 64, MAX_BYTES = 2048 };

typedef struct {
    unsigned char kind;     /* 0 glyph, 1 inline graphic */
    unsigned char value;    /* glyph byte or graphic id */
    unsigned char ink;      /* palette block in force */
    unsigned char space;    /* a break opportunity */
    short x;                /* pen position in its line */
    short line;
    short w;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int count;
    int line_w[MAX_LINES];
    int lines, pages;
} Layout;

/* SRC with every substitution spliced in (one level, as the game expands
 * a line before drawing it, Text_DrawLine.c:18-88). */
static int expand(const unsigned char *src, int n, const KitTextStyle *st, unsigned char *out)
{
    int o = 0;
    for (int i = 0; src && i < n && src[i]; i++) {
        unsigned int b = src[i];
        if ((b & 0xc0) == 0xc0) {
            if (i + 1 >= n)
                break;
            if ((b & 0x1f) == 10 && st->substitute) {
                int len = 0;
                const unsigned char *s = st->substitute(st->user, src[i + 1], &len);
                for (int k = 0; s && k < len && s[k] && o < MAX_BYTES - 2; k++)
                    out[o++] = s[k];
                i++;
                continue;
            }
            if (o >= MAX_BYTES - 2)
                break;
            out[o++] = (unsigned char)b;
            out[o++] = src[++i];
            continue;
        }
        if (o >= MAX_BYTES - 2)
            break;
        out[o++] = (unsigned char)b;
    }
    return o;
}

static void end_line(Layout *l, int pen)
{
    if (l->lines < MAX_LINES)
        l->line_w[l->lines] = pen;
    l->lines++;
}

static void layout(Layout *l, const unsigned char *src, int n, int width, const KitTextStyle *st)
{
    static unsigned char bytes[MAX_BYTES];
    n = expand(src, n, st, bytes);
    l->count = l->lines = 0;
    l->pages = 1;
    int pen = 0, page = 0, ink = st->ink, line_start = 0, any = 0;
    for (int i = 0; i < n; i++) {
        unsigned int b = bytes[i];
        Unit u = {0, 0, (unsigned char)ink, 0, 0, 0, 0};
        if ((b & 0xc0) == 0xc0) {
            unsigned int code = b & 0x1f, arg = bytes[++i];
            if (code == 1) {
                /* the page ends; text after it is the next page
                 * (Obj_BuildWindowTextPage.c:380-403) */
                if (i + 1 < n)
                    l->pages++;
                page++;
                continue;
            }
            if (page != st->page)
                continue;
            if (code == 0 || code == 8) {
                end_line(l, pen + (code == 8 ? 12 : 0));
                pen = 0, line_start = l->count, any = 0;
                continue;
            }
            if (code == 5) {
                if (!st->keep_colors)
                    ink = (int)arg;
                continue;
            }
            if (code == 12) {
                pen -= (int)arg;
                continue;
            }
            if (code == 13) {
                pen += (int)arg;
                continue;
            }
            if (code == 15) {
                pen += arg == 0 ? 6 : 0;
                continue;
            }
            if (code != 11 || st->no_inline)
                continue;
            u.kind = 1, u.value = (unsigned char)arg;
            u.w = (short)kit_inline_graphic(NULL, KIT_ALL, 0, 0, arg, st->tick, st->item_icons);
        } else {
            if (page != st->page)
                continue;
            u.value = (unsigned char)b;
            u.w = (short)font_glyph_width(b);
            u.space = b == 0x01;
        }
        if (l->count >= MAX_UNITS)
            break;
        /* wrap: move the word this unit ends to a new line */
        if (st->wrap && width > 0 && !u.space && pen + u.w > width && any) {
            int cut = l->count;
            while (cut > line_start && !l->units[cut - 1].space)
                cut--;
            if (cut > line_start) {
                int shift = l->units[cut].x, upto = l->count;
                if (cut == upto)
                    shift = pen;
                /* the line ends before the spaces that precede the word */
                int end = cut;
                while (end > line_start && l->units[end - 1].space)
                    end--;
                end_line(l, end > line_start ? l->units[end - 1].x + l->units[end - 1].w : 0);
                for (int k = cut; k < upto; k++) {
                    l->units[k].x = (short)(l->units[k].x - shift);
                    l->units[k].line = (short)l->lines;
                }
                pen -= shift;
                line_start = cut;
            } else {
                end_line(l, pen);
                pen = 0, line_start = l->count;
            }
        }
        u.x = (short)pen, u.line = (short)l->lines;
        l->units[l->count++] = u;
        pen += u.w;
        any = 1;
    }
    end_line(l, pen);
    if (l->lines > MAX_LINES)
        l->lines = MAX_LINES;
    if (st->max_lines > 0 && l->lines > st->max_lines)
        l->lines = st->max_lines;
}

static KitTextInfo info_of(const Layout *l, const KitTextStyle *st)
{
    KitTextInfo info = {0};
    int pitch = st->pitch > 0 ? st->pitch : 16;
    for (int i = 0; i < l->lines; i++)
        if (l->line_w[i] > info.w)
            info.w = l->line_w[i];
    info.lines = l->lines;
    info.h = l->lines > 0 ? sat((long long)(l->lines - 1) * pitch + 16) : 0;
    for (int i = 0; i < l->count; i++)
        if (l->units[i].line < l->lines)
            info.units++;
    info.pages = l->pages;
    return info;
}

static const KitTextStyle plain = {.reveal = -1};

KitTextInfo kit_text_measure(const unsigned char *encoded, int length, int width, const KitTextStyle *style)
{
    static Layout l;
    if (!style)
        style = &plain;
    layout(&l, encoded, length, width, style);
    return info_of(&l, style);
}

static void glyph(Canvas *c, UiRect clip, int x, int y, const Unit *u, const KitTextStyle *st, int shadow)
{
    unsigned int colors[4] = {0};
    if (st->colors)
        memcpy(colors, st->colors, sizeof colors);
    else if (font_palette_colors(u->ink, colors) != 0)
        return;
    if (shadow && st->shadow_color)
        colors[1] = colors[2] = colors[3] = st->shadow_color;
    font_draw_colors(c, clip, x, y, &u->value, 1, colors);
}

KitTextInfo kit_text_draw(Canvas *c, UiRect clip, UiRect r, const unsigned char *encoded, int length,
                          const KitTextStyle *style)
{
    static Layout l;
    static Canvas scratch;
    if (!style)
        style = &plain;
    layout(&l, encoded, length, r.w, style);
    KitTextInfo info = info_of(&l, style);
    int pitch = style->pitch > 0 ? style->pitch : 16;
    int top = sat(style->valign == KIT_MIDDLE   ? r.y + ((long long)r.h - info.h) / 2
                  : style->valign == KIT_BOTTOM ? (long long)r.y + r.h - info.h
                                                : r.y);
    int left = r.x;
    if (style->align == KIT_CENTER)
        left = sat(r.x + ((long long)r.w - info.w) / 2);
    else if (style->align == KIT_RIGHT)
        left = sat((long long)r.x + r.w - info.w);
    info.box = (UiRect){left, top, info.w, info.h};
    if (!c || !encoded)
        return info;
    /* a faded text is drawn opaque on a scratch canvas and composited */
    Canvas *target = c;
    int fade = style->alpha > 0 && style->alpha < 255;
    UiRect area = ui_rect_intersect(ui_rect_intersect(clip, KIT_ALL), kit_inset(info.box, -2));
    if (fade) {
        for (int y = area.y; y < area.y + area.h; y++)
            memset(&scratch.px[y][area.x], 0, (size_t)area.w * sizeof scratch.px[0][0]);
        target = &scratch;
    }
    for (int pass = style->shadow ? 0 : 1; pass < 2; pass++) {
        int shown = 0;
        for (int i = 0; i < l.count; i++) {
            const Unit *u = &l.units[i];
            if (u->line >= l.lines)
                continue;
            if (style->reveal >= 0 && shown++ >= style->reveal)
                break;
            int lw = l.line_w[u->line];
            long long lx = style->align == KIT_CENTER ? r.x + ((long long)r.w - lw) / 2
                           : style->align == KIT_RIGHT ? (long long)r.x + r.w - lw
                                                       : r.x;
            int x = sat(lx + u->x + (pass == 0)), y = sat(top + (long long)u->line * pitch + (pass == 0));
            if (u->kind == 1) {
                if (pass == 1)
                    kit_inline_graphic(target, clip, x, y, u->value, style->tick, style->item_icons);
            } else {
                glyph(target, clip, x, y, u, style, pass == 0);
            }
        }
    }
    if (fade)
        kit_layer(c, area, &scratch, style->alpha);
    return info;
}

KitTextInfo kit_text_message(Canvas *c, UiRect clip, UiRect r, int message, const KitTextStyle *style)
{
    int length = 0;
    const unsigned char *m = message >= 0 ? text_message(message / 1000, message % 1000, &length) : NULL;
    /* a message that ends with code 1 keeps that code's argument at
     * [length]; the walk stops at the code either way */
    return kit_text_draw(c, clip, r, m, m ? length + 1 : 0, style);
}

int kit_text_glyphs(Canvas *c, UiRect clip, int x, int y, const unsigned char *glyphs, const int *xoff, const int *inks,
                    int count, int ink)
{
    if (!glyphs || count <= 0)
        return 0;
    int drawn = 0;
    long long pen = x;
    for (int i = 0; i < count; i++) {
        unsigned int b = glyphs[i];
        long long gx = xoff ? (long long)x + xoff[i] : pen;
        if (b == 0 || (b & 0xc0) == 0xc0)
            continue;
        pen += font_glyph_width(b);
        unsigned int colors[4];
        if (font_palette_colors(inks ? inks[i] : ink, colors) != 0)
            continue;
        drawn++;
        /* a 16x16 cell that far out is off the canvas, and its edges would pass the int range */
        if (!c || gx < -(1 << 24) || gx > (1 << 24) || y < -(1 << 24) || y > (1 << 24))
            continue;
        unsigned char one = (unsigned char)b;
        font_draw_colors(c, clip, (int)gx, y, &one, 1, colors);
    }
    return drawn;
}

/* ---------------------------------------------------------- markup */

static int put(unsigned char *out, int cap, int *n, unsigned int a, int b)
{
    if (*n + (b >= 0 ? 2 : 1) > cap)
        return -1;
    out[(*n)++] = (unsigned char)a;
    if (b >= 0)
        out[(*n)++] = (unsigned char)b;
    return 0;
}

static int tag(const char *t, int len, unsigned char *out, int cap, int *n)
{
    static const struct { const char *name; int id; } buttons[] = {{"A", 4}, {"B", 5}, {"X", 6}, {"Y", 7}, {"R", 9}};
    static const struct { const char *name; int code; } codes[] = {
        {"icon", 11}, {"color", 5}, {"sub", 10}, {"left", 12}, {"right", 13},
    };
    char name[16] = {0};
    long arg = -1;
    int k = 0;
    while (k < len && t[k] != ':' && k < 15)
        name[k] = t[k], k++;
    if (k < len && t[k] == ':') {
        char *end = NULL;
        arg = strtol(t + k + 1, &end, 0);
        if (end != t + len)
            return -1;
    } else if (k != len) {
        return -1;
    }
    for (unsigned int i = 0; i < sizeof buttons / sizeof buttons[0]; i++)
        if (arg < 0 && strcmp(name, buttons[i].name) == 0)
            return put(out, cap, n, 0xc0 | 11, buttons[i].id);
    for (unsigned int i = 0; i < sizeof codes / sizeof codes[0]; i++)
        if (strcmp(name, codes[i].name) == 0)
            return arg < 0 || arg > 255 ? -1 : put(out, cap, n, 0xc0 | (unsigned int)codes[i].code, (int)arg);
    if (strcmp(name, "item") == 0)
        return arg == 0 || arg == 1 ? put(out, cap, n, 0xc0 | 11, 10 + (int)arg) : -1;
    if (strcmp(name, "space") == 0 && arg < 0)
        return put(out, cap, n, 0xc0 | 15, 0);
    if (strcmp(name, "page") == 0 && arg < 0)
        return put(out, cap, n, 0xc0 | 1, 0);
    if (strcmp(name, "glyph") == 0)
        return arg > 0 && arg < 0xc0 ? put(out, cap, n, (unsigned int)arg, -1) : -1;
    if (strcmp(name, "msg") == 0 && arg >= 0) {
        int length = 0;
        const unsigned char *m = text_message((int)(arg / 1000), (int)(arg % 1000), &length);
        for (int i = 0; m && i < length && m[i]; i++) {
            /* stop at the message's own end code, keep everything else */
            if ((m[i] & 0xc0) == 0xc0) {
                if (i + 1 > length || (m[i] & 0x1f) == 1)
                    break;
                if (put(out, cap, n, m[i], m[i + 1]) != 0)
                    return -1;
                i++;
            } else if (put(out, cap, n, m[i], -1) != 0) {
                return -1;
            }
        }
        return 0;
    }
    return -1;
}

int kit_text_encode(const char *markup, unsigned char *out, int capacity)
{
    if (!markup || !out || capacity < 0)
        return -1;
    int n = 0;
    for (const char *p = markup; *p; p++) {
        if (*p == '{' && p[1] == '{') {
            p++;
        } else if (*p == '{') {
            const char *end = strchr(p, '}');
            if (!end || tag(p + 1, (int)(end - p - 1), out, capacity, &n) != 0)
                return -1;
            p = end;
            continue;
        }
        char one[2] = {*p, 0};
        int k = text_encode_ascii(one, out + n, capacity - n);
        if (k < 0)
            return -1;
        n += k;
    }
    return n;
}

KitTextInfo kit_text_markup(Canvas *c, UiRect clip, UiRect r, const char *markup, const KitTextStyle *style)
{
    static unsigned char bytes[MAX_BYTES];
    int n = kit_text_encode(markup, bytes, sizeof bytes);
    return kit_text_draw(c, clip, r, bytes, n > 0 ? n : 0, style);
}

KitTextInfo kit_text_format(Canvas *c, UiRect clip, UiRect r, const KitTextStyle *style, const char *format, ...)
{
    char text[512];
    va_list args;
    va_start(args, format);
    vsnprintf(text, sizeof text, format, args);
    va_end(args);
    return kit_text_markup(c, clip, r, text, style);
}

/* ---------------------------------------------------------- glyphs */

int kit_glyph_image(unsigned int glyph, int ink, UiImage *out)
{
    enum { SLOTS = 256 };
    static struct { unsigned int glyph; int ink, used; unsigned int px[256]; } cache[SLOTS];
    static int next;
    if (!out)
        return -1;
    *out = (UiImage){0, 0, NULL};
    unsigned int colors[4];
    if (glyph == 0 || glyph >= 0xc0 || font_palette_colors(ink, colors) != 0)
        return -1;
    for (int i = 0; i < SLOTS; i++)
        if (cache[i].used && cache[i].glyph == glyph && cache[i].ink == ink) {
            *out = (UiImage){16, 16, cache[i].px};
            return 0;
        }
    static Canvas scratch;
    for (int y = 0; y < 16; y++)
        memset(&scratch.px[y][0], 0, 16 * sizeof scratch.px[0][0]);
    unsigned char b = (unsigned char)glyph;
    font_draw_colors(&scratch, (UiRect){0, 0, 16, 16}, 0, 0, &b, 1, colors);
    int slot = next++ % SLOTS;
    cache[slot].glyph = glyph, cache[slot].ink = ink, cache[slot].used = 1;
    for (int y = 0; y < 16; y++)
        memcpy(&cache[slot].px[16 * y], &scratch.px[y][0], 16 * sizeof scratch.px[0][0]);
    *out = (UiImage){16, 16, cache[slot].px};
    return 0;
}
