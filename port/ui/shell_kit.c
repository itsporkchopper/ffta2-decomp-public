#include "shell_kit.h"

#include <string.h>

#include "font.h"
#include "gpu2d.h"
#include "input.h"
#include "io.h"
#include "lift.h"
#include "widgets.h"

enum { KEY_A = 1 };

static int layout_index(const Dsl *dsl, int layout_id, int element_id)
{
    const DslLayout *l = dsl ? dsl_layout(dsl, layout_id) : NULL;
    if (!l)
        return -1;
    for (int i = 0; i < l->count; i++)
        if (l->elements[i].id == element_id)
            return i;
    return -1;
}

int shell_draw_group(Canvas *c, UiRect clip, int ox, int oy, const Dsl *dsl, int layout_id, int group_id)
{
    const DslLayout *l = dsl ? dsl_layout(dsl, layout_id) : NULL;
    int at = layout_index(dsl, layout_id, group_id);
    if (!l || at < 0)
        return 0;
    const DslElement *g = &l->elements[at];
    int end = g->kind == DSL_GROUP ? at + g->span : at;
    int drawn = 0;
    for (int i = at; i <= end && i < l->count; i++) {
        const DslElement *e = &l->elements[i];
        if (e->kind == DSL_IMAGE && dsl_draw_image(c, clip, ox + e->x, oy + e->y, dsl, e) == 0)
            drawn++;
    }
    return drawn;
}

int shell_draw_element(Canvas *c, UiRect clip, int ox, int oy, const Dsl *dsl, int layout_id, int element_id)
{
    const DslElement *e = dsl ? dsl_find(dsl, layout_id, element_id) : NULL;
    return e && dsl_draw_image(c, clip, ox + e->x, oy + e->y, dsl, e) == 0;
}

void shell_draw_number(Canvas *c, UiRect clip, int ox, int oy, const Dsl *dsl, int layout_id, int group_id, long value)
{
    const DslLayout *l = dsl ? dsl_layout(dsl, layout_id) : NULL;
    int at = layout_index(dsl, layout_id, group_id);
    if (!l || at < 0 || l->elements[at].kind != DSL_GROUP || l->elements[at].number_mode != 1)
        return;
    const DslElement *g = &l->elements[at];
    int count = g->match_count;
    long limit = 1;
    for (int i = 0; i < count; i++)
        limit *= 10;
    if (value < 0)
        value = 0;
    if (value > limit - 1)
        value = limit - 1;
    long place = limit / 10;
    for (int i = 0; i < count && at + 1 + i < l->count; i++, place /= 10) {
        const DslElement *e = &l->elements[at + 1 + i];
        if (e->kind != DSL_IMAGE)
            continue;
        if (!(g->flags & 0x10) && place > 1 && value < place)
            continue;
        DslElement digit = *e;
        digit.rect = g->digit_rect_base + (int)(value / place % 10);
        dsl_draw_image(c, clip, ox + e->x, oy + e->y, dsl, &digit);
    }
}

static void span_map(int e0, int e1, int b0, int b1, int t0, int t1, int *o0, int *o1)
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

void shell_rebox(Canvas *c, UiRect clip, const Dsl *dsl, int layout_id, const int *ids, int count, UiRect target)
{
    const DslElement *e[32];
    int n = 0, x0 = 1 << 30, y0 = 1 << 30, x1 = -(1 << 30), y1 = -(1 << 30);
    for (int i = 0; i < count && n < 32; i++) {
        const DslElement *el = dsl ? dsl_find(dsl, layout_id, ids[i]) : NULL;
        if (!el || el->kind != DSL_IMAGE)
            continue;
        e[n++] = el;
        if (el->x < x0) x0 = el->x;
        if (el->y < y0) y0 = el->y;
        if (el->x + el->w > x1) x1 = el->x + el->w;
        if (el->y + el->h > y1) y1 = el->y + el->h;
    }
    for (int i = 0; i < n; i++) {
        DslElement copy = *e[i];
        int a0, a1, b0, b1;
        span_map(copy.x, copy.x + copy.w, x0, x1, target.x, target.x + target.w, &a0, &a1);
        span_map(copy.y, copy.y + copy.h, y0, y1, target.y, target.y + target.h, &b0, &b1);
        copy.w = a1 - a0;
        copy.h = b1 - b0;
        if (copy.w > 0 && copy.h > 0)
            dsl_draw_image(c, clip, a0, b0, dsl, &copy);
    }
}

static Canvas scratch;

Canvas *shell_layer(void)
{
    canvas_clear(&scratch, 0);
    return &scratch;
}

void shell_layer_composite(Canvas *c, UiRect r, int alpha)
{
    if (alpha <= 0)
        return;
    if (alpha > 31)
        alpha = 31;
    r = ui_rect_intersect(r, (UiRect){0, 0, UI_W, UI_H});
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++) {
            unsigned int s = scratch.px[y][x];
            if (!s)
                continue;
            if (alpha < 31) {
                unsigned int out = 0;
                for (int k = 0; k < 32; k += 8)
                    out |= ((((s >> k) & 255) * (unsigned int)alpha + 15) / 31) << k;
                s = out;
            }
            UiImage px = {1, 1, &s};
            canvas_blit(c, (UiRect){x, y, 1, 1}, x, y, &px, (UiRect){0, 0, 1, 1});
        }
}

static void fade(Canvas *c, UiRect r, int up, unsigned int factor)
{
    if (factor > 16)
        factor = 16;
    if (!factor)
        return;
    int a = (int)(factor * 255 / 16);
    if (up)
        canvas_fill(c, r, UI_RGBA(a, a, a, a));
    else
        canvas_dim(c, r, a);
}

void shell_brightness(Canvas *c, UiRect r, int engine, int y)
{
    if (y < 0) y = 0;
    if (y >= COMPOSE_HEIGHT) y = COMPOSE_HEIGHT - 1;
    ComposeLine line = gpu2d_compose_frame.scanlines[engine & 1][y];
    /* master brightness: mode 1 up, 2 down (compose_brightness) */
    unsigned int mode = line.brightness >> 14;
    if (mode == 1 || mode == 2)
        fade(c, r, mode == 1, line.brightness & 31);
    /* the colour effect's brightness up / down (BLDCNT mode 2 / 3, EVY;
     * compose_bgobj), as the screen fades use it on every layer */
    unsigned int effect = (line.effects >> 6) & 3;
    if (effect == 2 || effect == 3)
        fade(c, r, effect == 2, (line.weights >> 10) & 31);
}

/* fade's counterpart for art over a picture the presentation fades
 * itself (the widened 3D): only the canvas's own pixels change, by their
 * coverage, so the picture under its transparent ones is not faded twice */
static void fade_art(Canvas *c, UiRect r, int up, unsigned int factor)
{
    if (factor > 16)
        factor = 16;
    if (!factor)
        return;
    r = ui_rect_intersect(r, (UiRect){0, 0, UI_W, UI_H});
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++) {
            unsigned int p = c->px[y][x], a = p >> 24, out = p & 0xff000000u;
            for (int k = 0; k < 3; k++) {
                unsigned int v = (p >> (8 * k)) & 255;
                v = up ? v + (a - v) * factor / 16 : v - v * factor / 16;
                out |= v << (8 * k);
            }
            c->px[y][x] = out;
        }
}

void shell_brightness_art(Canvas *c, UiRect r, int engine, int y)
{
    if (y < 0) y = 0;
    if (y >= COMPOSE_HEIGHT) y = COMPOSE_HEIGHT - 1;
    ComposeLine line = gpu2d_compose_frame.scanlines[engine & 1][y];
    unsigned int mode = line.brightness >> 14;
    if (mode == 1 || mode == 2)
        fade_art(c, r, mode == 1, line.brightness & 31);
    unsigned int effect = (line.effects >> 6) & 3;
    if (effect == 2 || effect == 3)
        fade_art(c, r, effect == 2, (line.weights >> 10) & 31);
}

static unsigned int average(Canvas *c, int x0, int x1, int y0, int y1)
{
    unsigned int sum[3] = {0}, n = 0;
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < UI_H; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < UI_W; x++) {
            unsigned int p = c->px[y][x];
            for (int k = 0; k < 3; k++)
                sum[k] += (p >> (8 * k)) & 255;
            n++;
        }
    if (!n)
        return UI_RGBA(0, 0, 0, 255);
    return UI_RGBA(sum[0] / n, sum[1] / n, sum[2] / n, 255);
}

static void extend_sides(Canvas *c, UiRect column, int band)
{
    enum { ROWS = 96 };
    static unsigned int left[UI_H], right[UI_H];
    for (int y = 0; y < UI_H; y++) {
        int y0 = y - ROWS / 2, y1 = y + ROWS / 2;
        if (y0 < column.y) y0 = column.y;
        if (y1 > column.y + column.h) y1 = column.y + column.h;
        left[y] = average(c, column.x, column.x + band, y0, y1);
        right[y] = average(c, column.x + column.w - band, column.x + column.w, y0, y1);
    }
    for (int y = 0; y < UI_H; y++) {
        for (int x = 0; x < column.x; x++) {
            /* full colour at the column, 45% at the canvas edge */
            unsigned int keep = 115 + 140 * (unsigned int)x / (unsigned int)(column.x ? column.x : 1);
            unsigned int p = left[y], out = 255u << 24;
            for (int k = 0; k < 24; k += 8)
                out |= (((p >> k) & 255) * keep / 255) << k;
            c->px[y][x] = out;
        }
        int r0 = column.x + column.w;
        for (int x = r0; x < UI_W; x++) {
            unsigned int keep = 115 + 140 * (unsigned int)(UI_W - 1 - x) / (unsigned int)(UI_W - r0 > 1 ? UI_W - r0 - 1 : 1);
            unsigned int p = right[y], out = 255u << 24;
            for (int k = 0; k < 24; k += 8)
                out |= (((p >> k) & 255) * keep / 255) << k;
            c->px[y][x] = out;
        }
    }
}

void shell_extend_sides(Canvas *c, UiRect column) { extend_sides(c, column, 16); }

static unsigned int faded(unsigned int p, unsigned int keep)
{
    unsigned int out = 255u << 24;
    for (int k = 0; k < 24; k += 8)
        out |= (((p >> k) & 255) * keep / 255) << k;
    return out;
}

void shell_extend_around(Canvas *c, UiRect picture)
{
    /* the picture's outermost pixels: its art can reach within a few
     * pixels of its edge (the prologue's thought bubbles) */
    enum { BAND = 2, COLS = 96 };
    static unsigned int top[UI_W], bottom[UI_W];
    int y0 = picture.y, y1 = picture.y + picture.h;
    for (int x = picture.x; x < picture.x + picture.w; x++) {
        int x0 = x - COLS / 2, x1 = x + COLS / 2;
        if (x0 < picture.x) x0 = picture.x;
        if (x1 > picture.x + picture.w) x1 = picture.x + picture.w;
        top[x] = average(c, x0, x1, y0, y0 + BAND);
        bottom[x] = average(c, x0, x1, y1 - BAND, y1);
    }
    for (int x = picture.x; x < picture.x + picture.w; x++) {
        /* full colour at the picture, 45% at the canvas edge */
        for (int y = 0; y < y0; y++)
            c->px[y][x] = faded(top[x], 115 + 140 * (unsigned int)y / (unsigned int)(y0 > 1 ? y0 : 1));
        for (int y = y1; y < UI_H; y++)
            c->px[y][x] = faded(bottom[x], 115 + 140 * (unsigned int)(UI_H - 1 - y) / (unsigned int)(UI_H - y1 > 1 ? UI_H - y1 - 1 : 1));
    }
    extend_sides(c, (UiRect){picture.x, 0, picture.w, UI_H}, BAND);
}

int shell_screen_flat(int engine, unsigned int *rgba)
{
    unsigned int power = IO16(0x304), first = 0;
    int lit = (power & 1) && (power & (engine ? 0x200 : 0x2));
    for (int y = 0; y < GPU_H; y++)
        for (int x = 0; x < GPU_W; x++) {
            unsigned int px = lit ? gpu2d_frame[engine & 1][y][x] & 0x3ffff : 0;
            if (y == 0 && x == 0)
                first = px;
            else if (px != first)
                return 0;
        }
    /* 6-bit channels widened as gpu2d_screens_rgb does */
    unsigned int r = first & 63, g = (first >> 6) & 63, b = (first >> 12) & 63;
    *rgba = UI_RGBA(r << 2 | r >> 4, g << 2 | g >> 4, b << 2 | b >> 4, 255);
    return 1;
}

void shell_transition(Canvas *c, ViewFrame *frame, int engine)
{
    unsigned int colour;
    if (shell_screen_flat(engine, &colour)) {
        frame->backdrop = colour;
        canvas_fill(c, (UiRect){0, 0, UI_W, UI_H}, colour);
        return;
    }
    frame->backdrop = UI_RGBA(0, 0, 0, 255);
    const ComposeFrame *f = &gpu2d_compose_frame;
    UiRect pic = {(UI_W - COMPOSE_WIDTH) / 2, (UI_H - COMPOSE_HEIGHT) / 2, COMPOSE_WIDTH, COMPOSE_HEIGHT};
    for (int y = 0; y < COMPOSE_HEIGHT; y++)
        canvas_fill(c, (UiRect){pic.x, pic.y + y, pic.w, 1}, lift_backdrop(f, engine, y));
    lift_layers(c, f, engine, (UiRect){0, 0, COMPOSE_WIDTH, COMPOSE_HEIGHT}, pic.x, pic.y, LIFT_ALL);
    shell_extend_around(c, pic);
}

int shell_windows_draw(Canvas *c, ShellWindows *s, UiRect area)
{
    textwin_read(&s->windows);
    textwin_steer(&s->windows);
    s->count = 0;
    s->waits_a = s->choosing = 0;
    for (int i = 0; i < s->windows.count; i++) {
        const TextWindow *w = &s->windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        textwin_draw(c, w, area, TEXTWIN_MODAL);
        s->drawn[s->count] = textwin_layout(w, area, TEXTWIN_MODAL);
        s->index[s->count++] = i;
        s->waits_a |= w->waits_a;
        s->choosing |= w->choosing;
    }
    return s->count;
}

int shell_windows_pointer(ShellWindows *s, const UiEvent *e)
{
    for (int i = s->count - 1; i >= 0; i--)
        if (textwin_pointer(&s->windows.w[s->index[i]], s->drawn[i], e->x, e->y))
            return 1;
    for (int i = 0; i < s->count; i++)
        if (s->windows.w[s->index[i]].waits_a) {
            ui_inject_buttons(KEY_A, 1);
            return 1;
        }
    return 0;
}

int shell_text_width(const unsigned char *encoded, int length)
{
    int n = 0;
    while (n < length && encoded[n])
        n++;
    return font_measure(encoded, n);
}
