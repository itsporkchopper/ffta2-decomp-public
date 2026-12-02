#include "kit_layout.h"

#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "kit.h"
#include "kit_anim.h"
#include "kit_draw.h"
#include "kit_window.h"
#include "text.h"

/* V clamped to int: positions are summed in long long, as the origin, the
 * item count and the scroll may be any int; past the int range is off the
 * canvas either way. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

struct KitLayout {
    const Dsl *dsl;
    const DslLayout *info;
    int count;
    int language;   /* the language it was opened in: its textures load from there */
    KitElement *elements;
};

static const char *const files[] = {
    "Data", "Wireless", "World_gra", "auc_auction", "auc_sys", "battle_clear", "bt_serch", "bt_status",
    "cha_make", "gil", "help", "hensei", "hensei_item", "mini_map", "name", "pub_clan",
    "quest_report", "quest_result", "report_only", "shop_menu", "title", "titleroop",
};

int kit_layout_file_count(void) { return (int)(sizeof files / sizeof files[0]); }
const char *kit_layout_file(int i) { return i >= 0 && i < kit_layout_file_count() ? files[i] : NULL; }

int kit_layout_ids(const char *name)
{
    const Dsl *dsl;
    return dsl_open(name, &dsl) == 0 ? dsl_layout_count(dsl) : 0;
}

int kit_layout_id(const char *name, int index)
{
    const Dsl *dsl;
    if (index < 0 || dsl_open(name, &dsl) != 0 || index >= dsl_layout_count(dsl))
        return -1;
    /* ids are u16 and need not be dense */
    for (int id = 0; id < 0x10000; id++) {
        const DslLayout *l = dsl_layout(dsl, id);
        if (l && l->table_index == index)
            return id;
    }
    return -1;
}

static void init_element(KitElement *k, const DslElement *e)
{
    KitLayout *cells = k->cells;
    memset(k, 0, sizeof *k);
    k->cells = cells;
    k->e = *e;
    k->visible = e->flags & 1;
    k->opacity = e->kind == DSL_IMAGE ? e->opacity & 0x1f : 0x1f;
    k->selected = -1;
}

void kit_layout_reset(KitLayout *l)
{
    for (int i = 0; l && i < l->count; i++) {
        init_element(&l->elements[i], &l->info->elements[i]);
        if (l->elements[i].cells)
            kit_layout_reset(l->elements[i].cells);
    }
}

static int open_layout(const Dsl *dsl, int layout_id, KitLayout **out)
{
    const DslLayout *info = dsl_layout(dsl, layout_id);
    if (!info)
        return -1;
    KitLayout *l = calloc(1, sizeof *l);
    if (!l)
        return -1;
    l->dsl = dsl, l->info = info, l->count = info->count;
    l->language = kit_language();
    l->elements = calloc(info->count ? (size_t)info->count : 1, sizeof *l->elements);
    if (!l->elements) {
        free(l);
        return -1;
    }
    kit_layout_reset(l);
    *out = l;
    return 0;
}

int kit_layout_open(const char *name, int layout_id, KitLayout **out)
{
    const Dsl *dsl;
    if (!out)
        return -1;
    *out = NULL;
    if (dsl_open(name, &dsl) != 0)
        return -1;
    return open_layout(dsl, layout_id, out);
}

void kit_layout_free(KitLayout *l)
{
    if (!l)
        return;
    for (int i = 0; i < l->count; i++)
        kit_layout_free(l->elements[i].cells);
    free(l->elements);
    free(l);
}

const Dsl *kit_layout_dsl(const KitLayout *l) { return l ? l->dsl : NULL; }
const DslLayout *kit_layout_info(const KitLayout *l) { return l ? l->info : NULL; }
int kit_layout_count(const KitLayout *l) { return l ? l->count : 0; }

KitElement *kit_layout_at(KitLayout *l, int index)
{
    return l && index >= 0 && index < l->count ? &l->elements[index] : NULL;
}

KitElement *kit_layout_find(KitLayout *l, int id)
{
    for (int i = 0; l && i < l->count; i++)
        if (l->elements[i].e.id == id)
            return &l->elements[i];
    return NULL;
}

/* The elements a call on K covers: K, and a group's span after it. */
static int span_of(const KitLayout *l, const KitElement *k)
{
    int n = 1 + (k->e.kind == DSL_GROUP ? k->e.span : 0), index = (int)(k - l->elements);
    return index + n > l->count ? l->count - index : n;
}

int kit_layout_show(KitLayout *l, int id, int visible)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k)
        return 0;
    for (int i = 0, n = span_of(l, k); i < n; i++)
        k[i].visible = visible != 0;
    return 1;
}

int kit_layout_show_one(KitLayout *l, int id, int visible)
{
    KitElement *k = kit_layout_find(l, id);
    if (k)
        k->visible = visible != 0;
    return k != NULL;
}

int kit_layout_opacity(KitLayout *l, int id, int opacity)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k)
        return 0;
    for (int i = 0, n = span_of(l, k); i < n; i++)
        k[i].opacity = opacity & 0x1f;
    return 1;
}

int kit_layout_dim(KitLayout *l, int id, int dimmed)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k)
        return 0;
    for (int i = 0, n = span_of(l, k); i < n; i++)
        k[i].dimmed = dimmed != 0;
    return 1;
}

int kit_layout_text(KitLayout *l, int id, const unsigned char *encoded, int length)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k || k->e.kind != DSL_TEXT)
        return 0;
    int n = 0;
    /* one line: the game stops at code 0 or 1 (Text_DrawLine.c:18-88) */
    while (encoded && n < length && n < KIT_ELEMENT_TEXT - 2 && encoded[n]) {
        if ((encoded[n] & 0xc0) == 0xc0) {
            unsigned int code = encoded[n] & 0x1f;
            if (code == 0 || code == 1 || n + 1 >= length)
                break;
            k->text[n] = encoded[n], k->text[n + 1] = encoded[n + 1];
            n += 2;
            continue;
        }
        k->text[n] = encoded[n];
        n++;
    }
    k->text_length = n;
    return 1;
}

int kit_layout_message(KitLayout *l, int id, int message)
{
    int length = 0;
    const unsigned char *m = message >= 0 && message != 0xffff ? text_message(message / 1000, message % 1000, &length) : NULL;
    return kit_layout_text(l, id, m, m ? length + 1 : 0);
}

int kit_layout_markup(KitLayout *l, int id, const char *markup)
{
    unsigned char bytes[KIT_ELEMENT_TEXT];
    int n = kit_text_encode(markup, bytes, sizeof bytes);
    return kit_layout_text(l, id, bytes, n > 0 ? n : 0);
}

int kit_layout_format(KitLayout *l, int id, const char *format, ...)
{
    char text[256];
    va_list args;
    va_start(args, format);
    vsnprintf(text, sizeof text, format, args);
    va_end(args);
    return kit_layout_markup(l, id, text);
}

int kit_layout_number(KitLayout *l, int group_id, long value, int pad)
{
    KitElement *g = kit_layout_find(l, group_id);
    if (!g || g->e.kind != DSL_GROUP)
        return 0;
    if (value < 0)
        return 1;
    /* the digits are the next match_count elements (UiNumber_SetValue.c:20) */
    int index = (int)(g - l->elements), n = g->e.match_count;
    if (n > 9)
        n = 9;
    if (index + 1 + n > l->count)
        n = l->count - index - 1;
    if (n <= 0)
        return 1;
    long limit = 1;
    for (int i = 0; i < n; i++)
        limit *= 10;
    if (value > limit - 1)
        value = limit - 1;
    if (value > 99999999)
        value = 99999999;
    if (pad < 0)
        pad = (g->e.flags >> 4) & 1;
    char digits[16];
    snprintf(digits, sizeof digits, pad ? "%0*ld" : "%*ld", n, value);
    for (int i = 0; i < n; i++) {
        KitElement *d = &g[1 + i];
        if (d->e.kind != DSL_IMAGE)
            continue;
        if (digits[i] == ' ') {
            d->visible = 0;
        } else {
            d->e.rect = g->e.digit_rect_base + (digits[i] - '0');
            d->visible = 1;
        }
    }
    return 1;
}

int kit_layout_rect(KitLayout *l, int id, int rect)
{
    KitElement *k = kit_layout_find(l, id);
    if (k)
        k->e.rect = rect;
    return k != NULL;
}

int kit_layout_palette(KitLayout *l, int id, int palette)
{
    KitElement *k = kit_layout_find(l, id);
    if (k)
        k->e.palette = palette;
    return k != NULL;
}

int kit_layout_percent(KitLayout *l, int id, int percent)
{
    KitElement *k = kit_layout_find(l, id);
    if (k)
        k->width_percent = percent < 0 ? 0 : percent > 100 ? 100 : percent, k->visible = percent != 0;
    return k != NULL;
}

int kit_layout_move(KitLayout *l, int id, int x, int y)
{
    KitElement *k = kit_layout_find(l, id);
    if (k)
        k->e.x = x, k->e.y = y;
    return k != NULL;
}

int kit_layout_resize(KitLayout *l, int id, int w, int h)
{
    KitElement *k = kit_layout_find(l, id);
    if (k)
        k->e.w = w, k->e.h = h;
    return k != NULL;
}

/* --------------------------------------------------------------- rebox */

/* shell_kit.c:76-92: one axis of an element E0..E1 of a box B0..B1 mapped
 * to a box T0..T1, in long long (TARGET may be any int) */
static void rebox_span(long long e0, long long e1, long long b0, long long b1, long long t0, long long t1, long long *o0,
                       long long *o1)
{
    enum { MARGIN = 16 };
    int near0 = e0 <= b0 + MARGIN, near1 = e1 >= b1 - MARGIN;
    if (near0 && near1) {
        /* spans the box: both distances kept, stretched */
        *o0 = t0 + (e0 - b0);
        *o1 = t1 - (b1 - e1);
    } else if (near1) {
        /* by the far side: its distance to it kept, its size kept */
        *o0 = t1 - (b1 - e0);
        *o1 = t1 - (b1 - e1);
    } else {
        *o0 = t0 + (e0 - b0);
        *o1 = *o0 + (e1 - e0);
    }
}

int kit_layout_rebox(KitLayout *l, const int *ids, int count, UiRect target)
{
    if (!l || !ids || count <= 0)
        return 0;
    long long x0 = LLONG_MAX, y0 = LLONG_MAX, x1 = LLONG_MIN, y1 = LLONG_MIN;
    int any = 0;
    for (int i = 0; i < count; i++) {
        KitElement *k = kit_layout_find(l, ids[i]);
        if (!k || k->e.kind != DSL_IMAGE)
            continue;
        const DslElement *f = &l->info->elements[k - l->elements];
        x0 = f->x < x0 ? f->x : x0, y0 = f->y < y0 ? f->y : y0;
        x1 = (long long)f->x + f->w > x1 ? (long long)f->x + f->w : x1;
        y1 = (long long)f->y + f->h > y1 ? (long long)f->y + f->h : y1;
        any = 1;
    }
    if (!any)
        return 0;
    long long tx1 = (long long)target.x + target.w, ty1 = (long long)target.y + target.h;
    int shown = 0;
    for (int i = 0; i < count; i++) {
        KitElement *k = kit_layout_find(l, ids[i]);
        if (!k || k->e.kind != DSL_IMAGE)
            continue;
        const DslElement *f = &l->info->elements[k - l->elements];
        long long a0, a1, b0, b1;
        rebox_span(f->x, (long long)f->x + f->w, x0, x1, target.x, tx1, &a0, &a1);
        rebox_span(f->y, (long long)f->y + f->h, y0, y1, target.y, ty1, &b0, &b1);
        long long w = a1 - a0, h = b1 - b0;
        k->e.x = sat(a0), k->e.y = sat(b0);
        k->e.w = w > 0 ? sat(w) : 0, k->e.h = h > 0 ? sat(h) : 0;
        k->visible = w > 0 && h > 0;
        shown += k->visible;
    }
    return shown;
}

/* ------------------------------------------------------------ lists */

static KitLayout *cells_of(KitLayout *l, KitElement *k)
{
    if (!k->cells && k->e.kind == DSL_LIST)
        open_layout(l->dsl, k->e.cell_layout, &k->cells);
    return k->cells;
}

int kit_layout_list(KitLayout *l, int id, int items, KitListCell cell, void *user)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k || k->e.kind != DSL_LIST)
        return 0;
    k->items = items < 0 ? 0 : items;
    k->cell = cell, k->user = user;
    return 1;
}

static int list_rows(const KitElement *k)
{
    return k->visible_rows > 0 ? k->visible_rows : k->e.rows > 0 ? k->e.rows : 1;
}

static int list_cols(const KitElement *k)
{
    return k->e.cols > 0 ? k->e.cols : 1;
}

int kit_layout_select(KitLayout *l, int id, int item)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k || k->e.kind != DSL_LIST)
        return 0;
    k->selected = item;
    if (item < 0)
        return 1;
    int row = item / list_cols(k), rows = list_rows(k);
    if (row < k->scroll_row)
        k->scroll_row = row;
    if (row >= (long long)k->scroll_row + rows)
        k->scroll_row = row - rows + 1;
    return 1;
}

/* The list's rect relative to the DS screen: the cell layout's origin, its
 * cell size times the grid (UiElementRuntime.c:150-160). */
static int list_geometry(KitLayout *l, KitElement *k, UiRect *r, int *cw, int *ch)
{
    KitLayout *cells = cells_of(l, k);
    if (!cells)
        return -1;
    *cw = cells->info->width, *ch = cells->info->height;
    *r = (UiRect){cells->info->origin_x, cells->info->origin_y, sat((long long)*cw * list_cols(k)),
                  sat((long long)*ch * list_rows(k))};
    return 0;
}

UiRect kit_layout_list_rect(KitLayout *l, int id, int ox, int oy)
{
    KitElement *k = kit_layout_find(l, id);
    UiRect r = {0, 0, 0, 0};
    int cw, ch;
    if (k && k->e.kind == DSL_LIST && list_geometry(l, k, &r, &cw, &ch) == 0)
        r.x = sat((long long)r.x + ox), r.y = sat((long long)r.y + oy);
    return r;
}

UiRect kit_layout_cell_rect(KitLayout *l, int id, int item, int ox, int oy)
{
    KitElement *k = kit_layout_find(l, id);
    UiRect r, none = {0, 0, 0, 0};
    int cw, ch;
    if (!k || k->e.kind != DSL_LIST || item < 0 || item >= k->items || list_geometry(l, k, &r, &cw, &ch) != 0)
        return none;
    long long row = (long long)(item / list_cols(k)) - k->scroll_row,
              col = (long long)(item % list_cols(k)) - k->scroll_col;
    if (row < 0 || row >= list_rows(k) || col < 0 || col >= list_cols(k))
        return none;
    return (UiRect){sat((long long)ox + r.x + col * cw), sat((long long)oy + r.y + row * ch), cw, ch};
}

int kit_layout_cell_at(KitLayout *l, int id, int ox, int oy, int x, int y)
{
    KitElement *k = kit_layout_find(l, id);
    UiRect r;
    int cw, ch;
    if (!k || k->e.kind != DSL_LIST || list_geometry(l, k, &r, &cw, &ch) != 0 || cw <= 0 || ch <= 0)
        return -1;
    /* the one cell under X, Y, found directly (the cells tile the list
     * without overlap; trying every item takes as long as the item count) */
    long long dx = (long long)x - ox - r.x, dy = (long long)y - oy - r.y;
    if (dx < 0 || dy < 0)
        return -1;
    long long col = dx / cw, row = dy / ch;
    int cols = list_cols(k);
    if (row >= list_rows(k) || col >= cols)
        return -1;
    long long c = col + k->scroll_col, first = row + k->scroll_row;
    if (c < 0 || c >= cols || first < 0 || first * cols + c >= k->items)
        return -1;
    return (int)(first * cols + c);
}

/* ---------------------------------------------------------- drawing */

static Canvas scratch;
static int failures;

static void clear_scratch(UiRect r)
{
    r = ui_rect_intersect(r, KIT_ALL);
    for (int y = r.y; y < r.y + r.h; y++)
        memset(&scratch.px[y][r.x], 0, (size_t)r.w * sizeof scratch.px[0][0]);
}

/* Composite the scratch area: colour scaled by the tint and halved when
 * dimmed (the vertex colour's intensity), then alpha / 255. */
static void flush_scratch(Canvas *c, UiRect r, unsigned int tint, int dimmed, int alpha)
{
    r = ui_rect_intersect(r, KIT_ALL);
    if (tint || dimmed)
        for (int y = r.y; y < r.y + r.h; y++)
            for (int x = r.x; x < r.x + r.w; x++) {
                unsigned int p = scratch.px[y][x];
                if (!p)
                    continue;
                unsigned int out = p & 0xff000000u;
                for (int shift = 0; shift < 24; shift += 8) {
                    unsigned int v = (p >> shift) & 255;
                    if (tint)
                        v = v * ((tint >> shift) & 255) / 255;
                    if (dimmed)
                        v >>= 1;
                    out |= v << shift;
                }
                scratch.px[y][x] = out;
            }
    kit_layer(c, r, &scratch, alpha);
}

typedef struct {
    Canvas *c;
    UiRect clip;
    long long ox, oy;   /* where the DS screen's top-left is (any int plus cell offsets) */
    int opacity;        /* 0..128 */
    unsigned int tick;
    int waves;
    int depth;          /* lists inside list cells so far */
} Ctx;

static void draw_elements(const Ctx *ctx, KitLayout *l);

enum { MAX_LIST_DEPTH = 4 };

static void draw_image(const Ctx *ctx, KitLayout *l, KitElement *k)
{
    DslElement e = k->e;
    int x = sat(ctx->ox + e.x + (ctx->waves ? kit_wave((e.draw_flags >> 4) & 3, ctx->tick) : 0)),
        y = sat(ctx->oy + e.y);
    /* alpha = (opacity factor x weight) >> 7 of 31 (UiElementRuntime.c:434-438) */
    int alpha = (ctx->opacity * k->opacity) >> 7;
    if (alpha <= 0)
        return;
    UiRect clip = ctx->clip;
    if (k->width_percent > 0 && k->width_percent < 100) {
        /* cropped from the left at 1:1, at least a pixel (UiElementRuntime.c:77-86) */
        int w = (int)((long long)e.w * k->width_percent / 100);
        clip = ui_rect_intersect(clip, (UiRect){x, y, w > 0 ? w : 1, e.h});
    }
    if (alpha >= 31 && !k->dimmed && !k->tint) {
        failures += dsl_draw_image_as(ctx->c, clip, x, y, 0, 0, l->dsl, &e, k->palette_path) != 0;
        return;
    }
    UiRect area = ui_rect_intersect(clip, (UiRect){x, y, e.w, e.h});
    clear_scratch(area);
    failures += dsl_draw_image_as(&scratch, area, x, y, 0, 0, l->dsl, &e, k->palette_path) != 0;
    flush_scratch(ctx->c, area, k->tint, k->dimmed, alpha * 255 / 31);
}

static void draw_text(const Ctx *ctx, KitElement *k)
{
    if (k->text_length <= 0)
        return;
    int alpha = (ctx->opacity * k->opacity) >> 7;
    if (alpha <= 0)
        return;
    KitTextStyle st = kit_text_style(k->ink, KIT_LEFT);
    st.valign = KIT_TOP;
    st.keep_colors = 1; /* UI text drops {color} (Text_DrawLine.c) */
    st.shadow = (k->e.flags >> 1) & 1;
    st.tick = ctx->tick;
    unsigned int colors[4];
    if (k->tint || k->dimmed) {
        if (font_palette_colors(k->ink, colors) != 0)
            return;
        for (int v = 1; v < 4; v++) {
            unsigned int out = 0xff000000u;
            for (int shift = 0; shift < 24; shift += 8) {
                unsigned int ch = (colors[v] >> shift) & 255;
                if (k->tint)
                    ch = ch * ((k->tint >> shift) & 255) / 255;
                if (k->dimmed)
                    ch >>= 1;
                out |= ch << shift;
            }
            colors[v] = out;
        }
        st.colors = colors;
    }
    if (alpha < 31)
        st.alpha = alpha * 255 / 31 > 0 ? alpha * 255 / 31 : 1;
    int w = kit_text_measure(k->text, k->text_length, 0, &st).w;
    long long x = ctx->ox + k->e.x;
    int align = (k->e.flags >> 2) & 3;
    /* UiText_DrawElement.c:30-37 */
    if (align == 1)
        x += k->e.w - w - 1;
    else if (align == 2)
        x += (k->e.w - w - 1) >> 1;
    kit_text_draw(ctx->c, ctx->clip, (UiRect){sat(x), sat(ctx->oy + k->e.y), w + 2, 16}, k->text, k->text_length, &st);
}

/* UiList_UpdateSelectedRowMarker.c:21-42: cell element 0 (a group) and its
 * span show on the selected item only; element 4 takes its file rect + 1. */
static void mark_selected(KitLayout *cells, int selected)
{
    if (cells->count > 0 && cells->elements[0].e.kind == DSL_GROUP)
        for (int i = 0, n = span_of(cells, &cells->elements[0]); i < n; i++)
            cells->elements[i].visible = selected;
    if (cells->count > 4 && cells->elements[4].e.kind == DSL_IMAGE)
        cells->elements[4].e.rect = cells->info->elements[4].rect + (selected ? 1 : 0);
}

static void draw_list(const Ctx *ctx, KitLayout *l, KitElement *k)
{
    UiRect r;
    int cw, ch;
    /* a list cell that holds a list of itself (a corrupted file) would never end */
    if (ctx->depth >= MAX_LIST_DEPTH || k->items <= 0 || list_geometry(l, k, &r, &cw, &ch) != 0)
        return;
    KitLayout *cells = k->cells;
    int cols = list_cols(k), rows = list_rows(k);
    /* cells outside the list rect are skipped, not clipped (UiList_DrawItems.c:21-108);
     * only the grid cells in view are visited, in item order, as a list
     * may hold any count of items */
    for (long long row = k->scroll_row < 0 ? -(long long)k->scroll_row : 0; row < rows; row++) {
        long long first = (k->scroll_row + row) * cols;
        if (first >= k->items)
            break;
        for (int col = 0; col < cols; col++) {
            long long c = (long long)k->scroll_col + col;
            if (c < 0 || c >= cols || first + c >= k->items)
                continue;
            int item = (int)(first + c);
            kit_layout_reset(cells);
            mark_selected(cells, item == k->selected);
            if (k->cell && !k->cell(k->user, cells, item))
                continue;
            Ctx cell = *ctx;
            cell.ox += (long long)col * cw, cell.oy += row * ch;
            cell.opacity = ctx->opacity * k->opacity / 31;
            cell.depth = ctx->depth + 1;
            draw_elements(&cell, cells);
        }
    }
    /* the scrollbar when flag bit 5 is set and the rows can scroll
     * (UiList_RenderHandler.c:29-60): sx = listW - 7 */
    int total_rows = (int)(((long long)k->items + cols - 1) / cols);
    if ((k->e.flags & 0x20) && total_rows > rows) {
        int position = sat(((long long)cols * k->scroll_row + k->scroll_col) / cols);
        kit_scrollbar(ctx->c, ctx->clip, sat(ctx->ox + r.x + r.w - 7), sat(ctx->oy + r.y), sat((long long)ch * rows), rows,
                      total_rows, position, k->e.track_color, k->e.thumb_color);
    }
}

static void draw_elements(const Ctx *ctx, KitLayout *l)
{
    for (int i = 0; i < l->count; i++) {
        KitElement *k = &l->elements[i];
        if (!k->visible)
            continue;
        switch (k->e.kind) {
        case DSL_IMAGE: draw_image(ctx, l, k); break;
        case DSL_TEXT: draw_text(ctx, k); break;
        case DSL_LIST: draw_list(ctx, l, k); break;
        default: break;
        }
    }
}

int kit_layout_draw(Canvas *c, UiRect clip, int ox, int oy, KitLayout *l, const KitLayoutDraw *o)
{
    if (!c || !l)
        return -1;
    Ctx ctx = {c, clip, (long long)ox + (o ? o->dx : 0), (long long)oy + (o ? o->dy : 0),
               o && o->opacity > 0 ? o->opacity : 128, o ? o->tick : 0, o ? o->waves : 0, 0};
    if (ctx.opacity > 128)
        ctx.opacity = 128;
    failures = 0;
    int language = art_language();
    art_set_language(l->language);
    draw_elements(&ctx, l);
    art_set_language(language);
    return failures;
}

int kit_layout_draw_at(Canvas *c, UiRect clip, int x, int y, KitLayout *l, const KitLayoutDraw *o)
{
    return l ? kit_layout_draw(c, clip, sat((long long)x - l->info->origin_x), sat((long long)y - l->info->origin_y), l, o)
             : -1;
}

UiRect kit_layout_element_rect(KitLayout *l, int id, int ox, int oy)
{
    KitElement *k = kit_layout_find(l, id);
    if (!k)
        return (UiRect){0, 0, 0, 0};
    return (UiRect){sat((long long)ox + k->e.x), sat((long long)oy + k->e.y), k->e.w, k->e.h};
}
