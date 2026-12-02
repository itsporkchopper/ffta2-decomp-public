/* UI layout files (dsl.h; docs/formats/dsl.md, tools/ffta2dsl.py). */
#include "dsl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "romfs.h"

struct Dsl {
    int nlayouts;
    DslLayout *layouts;
    int nnames;
    char (*names)[256];
};

static unsigned int rd16(const unsigned char *p)
{
    return p[0] | p[1] << 8;
}

static int s16(const unsigned char *p)
{
    return (int)(short)rd16(p);
}

/* Descriptor size by kind (UiElementRuntime.c:184-198, :248-256). */
static int kind_size(int kind)
{
    switch (kind) {
    case DSL_GROUP: return 0x14;
    case DSL_IMAGE: return 0x18;
    case DSL_TEXT: return 0x10;
    case DSL_LIST: return 0x18;
    }
    return 0;
}

/* UiElement_GetAssociatedRecordSpan.c:12-33: the records after group I
 * that its match count covers, nested groups skipped whole. The game's loop
 * has no bound; a span past the layout fails (-1), as in ffta2dsl. */
static int span(const DslElement *e, int count, int i, int depth)
{
    if (depth > count)
        return -1;
    int matched = 0, s = i + 1;
    while (matched < e[i].match_count) {
        if (s >= count)
            return -1;
        if (e[s].parent == e[i].id) {
            matched++;
            if (e[s].kind == DSL_GROUP) {
                int inner = span(e, count, s, depth + 1);
                if (inner < 0)
                    return -1;
                s += inner;
            }
        }
        s++;
    }
    return s - (i + 1);
}

/* The layout at OFF (dsl.md "Layout"; include/ui_element.h:92-101). */
static int parse_layout(const unsigned char *d, unsigned int size, unsigned int off, DslLayout *l)
{
    if (off + 12 > size)
        return -1;
    l->count = d[off];
    l->origin_x = s16(d + off + 4), l->origin_y = s16(d + off + 6);
    l->width = (int)rd16(d + off + 8), l->height = (int)rd16(d + off + 10);
    DslElement *e = calloc(l->count ? (size_t)l->count : 1, sizeof *e);
    if (!e)
        return -1;
    l->elements = e;
    unsigned int o = off + 12;
    for (int i = 0; i < l->count; i++) {
        if (o + 16 > size)
            return -1;
        const unsigned char *p = d + o;
        DslElement *x = &e[i];
        /* the common 16 bytes (dsl.md "Element descriptor") */
        x->id = (int)rd16(p), x->parent = (int)rd16(p + 2);
        x->index = p[4], x->kind = p[5], x->flags = p[6];
        x->x = s16(p + 8), x->y = s16(p + 10), x->w = s16(p + 12), x->h = s16(p + 14);
        int n = kind_size(x->kind);
        /* other kinds have size 0 in the game; none is in the ROM */
        if (!n || o + (unsigned int)n > size)
            return -1;
        if (x->kind == DSL_GROUP) {
            x->match_count = p[16], x->number_mode = p[17], x->digit_rect_base = s16(p + 18);
        } else if (x->kind == DSL_IMAGE) {
            /* UiImage_InitFromDescriptor.c:24-40 */
            x->color1 = p[16], x->color2 = p[17];
            x->palette = p[18] ? p[18] - 1 : p[23];
            x->draw_flags = p[19], x->texture = p[20], x->rect = p[21], x->opacity = p[22];
        } else if (x->kind == DSL_LIST) {
            /* UiElementRuntime.c:143-176 */
            x->cell_layout = p[16], x->rows = p[17], x->cols = p[18];
            x->track_color = p[19], x->thumb_color = p[20];
        }
        o += (unsigned int)n;
    }
    for (int i = 0; i < l->count; i++)
        if (e[i].kind == DSL_GROUP && (e[i].span = span(e, l->count, i, 0)) < 0)
            return -1;
    return 0;
}

void dsl_free(Dsl *d)
{
    if (!d)
        return;
    for (int i = 0; i < d->nlayouts; i++)
        free((void *)d->layouts[i].elements);
    free(d->layouts);
    free(d->names);
    free(d);
}

int dsl_parse(const unsigned char *data, unsigned int size, Dsl **out)
{
    if (!out)
        return -1;
    *out = NULL;
    if (!data || size < 8)
        return -1;
    Dsl *d = calloc(1, sizeof *d);
    if (!d)
        return -1;
    /* dsl.md "File": u16 layout count at 4 (UiResource_FindLayoutById.c:21),
     * N x {u16 offset, u16 id} from 6 (:13-17), the u16 name-table offset
     * after them (UiResource_GetTextureNameCount.c:6-11) */
    unsigned int n = rd16(data + 4), table_end = 6 + 4 * n;
    int ok = table_end + 2 <= size;
    if (ok && n) {
        d->layouts = calloc(n, sizeof *d->layouts);
        ok = d->layouts != NULL;
    }
    for (unsigned int i = 0; ok && i < n; i++) {
        DslLayout *l = &d->layouts[i];
        l->id = (int)rd16(data + 6 + 4 * i + 2);
        l->table_index = (int)i;
        d->nlayouts = (int)i + 1;
        ok = parse_layout(data, size, rd16(data + 6 + 4 * i), l) == 0;
    }
    /* the name table: u8 count, then per entry a u8 length (name + NUL)
     * and the name (UiResource_GetTextureNameEntry.c:18-27); 0 = none */
    unsigned int names = ok ? rd16(data + table_end) : 0;
    if (ok && names) {
        ok = names < size;
        int count = ok ? data[names] : 0;
        unsigned int o = names + 1;
        if (ok && count) {
            d->names = calloc((size_t)count, sizeof *d->names);
            ok = d->names != NULL;
        }
        for (int k = 0; ok && k < count; k++) {
            ok = o < size;
            unsigned int len = ok ? data[o] : 0;
            ok = ok && o + 1 + len <= size && memchr(data + o + 1, 0, len) != NULL;
            if (ok) {
                memcpy(d->names[k], data + o + 1, len);   /* len <= 255, a NUL inside */
                d->nnames = k + 1;
            }
            o += 1 + len;
        }
    }
    if (!ok) {
        dsl_free(d);
        return -1;
    }
    *out = d;
    return 0;
}

/* ---------------------------------------------------------- loading */

typedef struct {
    char name[32];
    int language;
    Dsl *dsl;
} Open;

static Open *opened;
static int nopened, capopened;

static const char *const language_codes[4] = {"us", "de", "es", "fr"};
static int language;

int dsl_set_language(int index)
{
    if (index < 0 || index > 3)
        return -1;
    language = index;
    return 0;
}

int dsl_open(const char *name, const Dsl **out)
{
    if (!out)
        return -1;
    *out = NULL;
    size_t n = name ? strlen(name) : 0;
    if (n == 0 || n >= sizeof opened->name)
        return -1;
    for (size_t i = 0; i < n; i++) {
        char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'))
            return -1;
    }
    for (int i = 0; i < nopened; i++)
        if (opened[i].language == language && strcmp(opened[i].name, name) == 0) {
            *out = opened[i].dsl;
            return 0;
        }
    if (nopened == capopened) {
        int cap = capopened ? 2 * capopened : 8;
        Open *grown = realloc(opened, (size_t)cap * sizeof *grown);
        if (!grown)
            return -1;
        opened = grown, capopened = cap;
    }
    /* gMenuDslLocalizedPathFmt "menu/dsl_bin/%s/%s_dsl.bin", the language
     * code then the name (UiDslArchivePathFormat.c:1-2,
     * UiDsl_SubmitLoadDescriptor.c:11); the port is English, "us" */
    char path[96];
    snprintf(path, sizeof path, "menu/dsl_bin/%s/%s_dsl.bin", language_codes[language], name);
    unsigned int size = 0;
    unsigned char *data = romfs_read(path, &size);
    Dsl *d = NULL;
    int r = data ? dsl_parse(data, size, &d) : -1;
    free(data);
    if (r != 0)
        return -1;
    snprintf(opened[nopened].name, sizeof opened->name, "%s", name);
    opened[nopened].language = language;
    opened[nopened++].dsl = d;
    *out = d;
    return 0;
}

/* ---------------------------------------------------------- queries */

int dsl_layout_count(const Dsl *d)
{
    return d ? d->nlayouts : 0;
}

const DslLayout *dsl_layout(const Dsl *d, int id)
{
    for (int i = 0; d && i < d->nlayouts; i++)
        if (d->layouts[i].id == id)
            return &d->layouts[i];
    return NULL;
}

const DslElement *dsl_element(const Dsl *d, int layout_id, int index)
{
    const DslLayout *l = dsl_layout(d, layout_id);
    return l && index >= 0 && index < l->count ? &l->elements[index] : NULL;
}

const DslElement *dsl_find(const Dsl *d, int layout_id, int element_id)
{
    const DslLayout *l = dsl_layout(d, layout_id);
    for (int i = 0; l && i < l->count; i++)
        if (l->elements[i].id == element_id)
            return &l->elements[i];
    return NULL;
}

int dsl_texture_count(const Dsl *d)
{
    return d ? d->nnames : 0;
}

const char *dsl_texture_name(const Dsl *d, int texture)
{
    return d && texture >= 0 && texture < d->nnames ? d->names[texture] : NULL;
}

/* ---------------------------------------------------------- drawing */

/* menu/dst_bin/menu_color.bin, u16 BGR555 each (gMenuColorPath,
 * UiMenuColorAndItemIconPaths.c:10-11; UiColor_Get.c:5-6). */
static unsigned short *colors;
static int ncolors = -1;

/* Colour I as 5-bit channels. An index past the table is black, as
 * ffta2dsl draws it; without the table every colour is white. */
static void color5(int i, int rgb[3])
{
    if (ncolors < 0) {
        unsigned int size = 0;
        unsigned char *d = romfs_read("menu/dst_bin/menu_color.bin", &size);
        ncolors = 0;
        if (d && size >= 2 && (colors = malloc(size / 2 * sizeof *colors)) != NULL) {
            ncolors = (int)(size / 2);
            for (int k = 0; k < ncolors; k++)
                colors[k] = (unsigned short)rd16(d + 2 * k);
        }
        free(d);
    }
    unsigned int c = !colors ? 0x7fff : i >= 0 && i < ncolors ? colors[i] : 0;
    rgb[0] = (int)(c & 31), rgb[1] = (int)((c >> 5) & 31), rgb[2] = (int)((c >> 10) & 31);
}

typedef struct {
    const DslElement *e;
    UiImage img;
    UiRect rect;
    int textured, flip_h, flip_v, mode;
    int c1[3], c2[3];
    int w, h;          /* the quad's size: the element's, or a caller's */
} Quad;

static int quad_palette(const Dsl *d, const DslElement *e, Quad *q, const char *palette_path)
{
    if (!d || !e || e->kind != DSL_IMAGE || e->w <= 0 || e->h <= 0)
        return -1;
    memset(q, 0, sizeof *q);
    q->e = e;
    q->w = e->w, q->h = e->h;
    /* UiResource_ResolveTexture.c:5-8; an id past the name table draws
     * untextured, as ffta2dsl does */
    const char *name = dsl_texture_name(d, e->texture);
    if (name) {
        if ((palette_path ? art_ui_texture_palette_file(name, palette_path, &q->img)
                          : art_ui_texture_palette(name, e->palette, &q->img)) != 0 ||
            art_ui_texture_rect(name, e->rect, &q->rect) != 0)
            return -1;
        q->textured = 1;
        /* each cleared for a 1-pixel rect (UiImage_InitFromDescriptor.c:49-55) */
        q->flip_h = (e->draw_flags & 1) && q->rect.w > 1;
        q->flip_v = (e->draw_flags & 2) && q->rect.h > 1;
    }
    q->mode = (e->draw_flags >> 2) & 3;
    color5(e->color1, q->c1);
    color5(e->color2, q->c2);
    return 0;
}

static int quad(const Dsl *d, const DslElement *e, Quad *q)
{
    return quad_palette(d, e, q, NULL);
}

static unsigned int expand5(int c)
{
    return (unsigned int)(c << 3 | c >> 3);
}

/* Pixel I, J of the quad, premultiplied: ffta2dsl.draw_image's arithmetic
 * (UiImage_DrawQuad.c:65-178), colours as ui_rgb555 outputs them. */
static unsigned int quad_pixel(const Quad *q, int i, int j)
{
    int vc[3];
    if (q->mode == 1 || q->mode == 2) {
        /* mode 1 top to bottom, mode 2 left to right (UiImage_DrawQuad.c:150-157) */
        double f = q->mode == 1 ? (double)j / (q->h - 1 > 1 ? q->h - 1 : 1)
                                : (double)i / (q->w - 1 > 1 ? q->w - 1 : 1);
        for (int k = 0; k < 3; k++)
            vc[k] = (int)(q->c1[k] + (q->c2[k] - q->c1[k]) * f);
    } else {
        memcpy(vc, q->c1, sizeof vc);
    }
    if (!q->textured)
        return UI_RGBA(expand5(vc[0]), expand5(vc[1]), expand5(vc[2]), 255);
    /* the rect stretched over the quad, sampled under each pixel's centre;
     * mirroring swaps the ends less half a texel (:87-105) */
    UiRect r = q->rect;
    double s = (i + 0.5) * r.w / q->w;
    int u = q->flip_h ? (int)((double)(r.x + r.w) - 0.5 - s) : (int)(r.x + s);
    s = (j + 0.5) * r.h / q->h;
    int v = q->flip_v ? (int)((double)(r.y + r.h) - 0.5 - s) : (int)(r.y + s);
    u = u < 0 ? 0 : u >= q->img.w ? q->img.w - 1 : u;
    v = v < 0 ? 0 : v >= q->img.h ? q->img.h - 1 : v;
    unsigned int p = q->img.px[(size_t)v * q->img.w + u], a = p >> 24;
    if (a == 0 || (vc[0] == 31 && vc[1] == 31 && vc[2] == 31))
        return p;
    unsigned int out = a << 24;
    for (int k = 0; k < 3; k++) {
        unsigned int ch = (p >> (8 * k)) & 255;
        /* opaque: the 5-bit colour times the vertex colour, as the tool;
         * partial alpha (A3I5, A5I3): the premultiplied channel scaled */
        ch = a == 255 ? expand5((int)(ch >> 3) * vc[k] / 31) : ch * (unsigned int)vc[k] / 31;
        out |= ch << (8 * k);
    }
    return out;
}

static int draw_quad(Canvas *c, UiRect clip, int x, int y, const Quad *qp)
{
    const Quad q = *qp;
    if (clip.w <= 0 || clip.h <= 0)
        return 0;
    /* the quad within CLIP and the canvas; long long so far-off positions
     * cannot overflow */
    long long x0 = x, y0 = y, x1 = x0 + q.w, y1 = y0 + q.h;
    long long cx0 = clip.x > 0 ? clip.x : 0, cy0 = clip.y > 0 ? clip.y : 0;
    long long cx1 = (long long)clip.x + clip.w < UI_W ? (long long)clip.x + clip.w : UI_W;
    long long cy1 = (long long)clip.y + clip.h < UI_H ? (long long)clip.y + clip.h : UI_H;
    x0 = x0 > cx0 ? x0 : cx0, y0 = y0 > cy0 ? y0 : cy0;
    x1 = x1 < cx1 ? x1 : cx1, y1 = y1 < cy1 ? y1 : cy1;
    if (x1 <= x0 || y1 <= y0)
        return 0;
    /* a row at a time through canvas_blit, so blending is the canvas's */
    static unsigned int row[UI_W];
    UiImage line = {(int)(x1 - x0), 1, row};
    UiRect whole = {0, 0, UI_W, UI_H};
    for (long long ty = y0; ty < y1; ty++) {
        for (long long tx = x0; tx < x1; tx++)
            row[tx - x0] = quad_pixel(&q, (int)(tx - x), (int)(ty - y));
        canvas_blit(c, whole, (int)x0, (int)ty, &line, (UiRect){0, 0, line.w, 1});
    }
    return 0;
}

int dsl_draw_image(Canvas *c, UiRect clip, int x, int y, const Dsl *d, const DslElement *e)
{
    Quad q;
    if (!c || quad(d, e, &q) != 0)
        return -1;
    return draw_quad(c, clip, x, y, &q);
}

int dsl_draw_image_as(Canvas *c, UiRect clip, int x, int y, int w, int h, const Dsl *d, const DslElement *e,
                      const char *palette_path)
{
    Quad q;
    if (!c || quad_palette(d, e, &q, palette_path) != 0)
        return -1;
    if (w > 0 && h > 0)
        q.w = w, q.h = h;
    return draw_quad(c, clip, x, y, &q);
}

UiRect dsl_image_bounds(const Dsl *d, const DslElement *e)
{
    Quad q;
    int bx0 = 0, by0 = 0, bx1 = -1, by1 = -1;
    if (quad(d, e, &q) == 0 && (long long)e->w * e->h <= 1 << 20)
        for (int j = 0; j < e->h; j++)
            for (int i = 0; i < e->w; i++)
                if (quad_pixel(&q, i, j) >> 24) {
                    if (bx1 < 0)
                        bx0 = bx1 = i, by0 = by1 = j;
                    bx0 = i < bx0 ? i : bx0, by0 = j < by0 ? j : by0;
                    bx1 = i > bx1 ? i : bx1, by1 = j > by1 ? j : by1;
                }
    return bx1 < 0 ? (UiRect){0, 0, 0, 0} : (UiRect){bx0, by0, bx1 - bx0 + 1, by1 - by0 + 1};
}
