#include "kit_screen.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(UI_W * 9 == UI_H * 16, "the kit canvas is 16:9");
_Static_assert(2 * KIT_DS_W <= UI_W && KIT_DS_H <= UI_H, "two DS screens fit the canvas");

/* V clamped to int: geometry is computed in long long, as callers may pass
 * any int; a result past the int range saturates. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

UiRect kit_safe(int margin)
{
    return kit_inset(kit_canvas(), margin);
}

UiRect kit_place(int w, int h, UiRect in, int anchor, int dx, int dy)
{
    int ax = anchor & 3, ay = anchor & 12;
    long long x = ax == KIT_AT_RIGHT    ? (long long)in.x + in.w - w - dx
                  : ax == KIT_AT_CENTER ? in.x + ((long long)in.w - w) / 2 + dx
                                        : (long long)in.x + dx;
    long long y = ay == KIT_AT_BOTTOM   ? (long long)in.y + in.h - h - dy
                  : ay == KIT_AT_MIDDLE ? in.y + ((long long)in.h - h) / 2 + dy
                                        : (long long)in.y + dy;
    return (UiRect){sat(x), sat(y), w, h};
}

UiRect kit_fit(int w, int h, UiRect in, KitFit fit, int anchor)
{
    if (w <= 0 || h <= 0 || in.w <= 0 || in.h <= 0)
        return (UiRect){in.x, in.y, 0, 0};
    int ow = w, oh = h;
    switch (fit) {
    case KIT_FIT_STRETCH:
        return in;
    case KIT_FIT_CONTAIN:
    case KIT_FIT_COVER: {
        /* compare in.w / w with in.h / h without division */
        int wide = (long long)in.w * h > (long long)in.h * w;   /* IN is wider than the art */
        if ((fit == KIT_FIT_CONTAIN) == wide)
            oh = in.h, ow = (int)((long long)w * in.h / h);
        else
            ow = in.w, oh = (int)((long long)h * in.w / w);
        break;
    }
    case KIT_FIT_INTEGER: {
        int k = in.w / w < in.h / h ? in.w / w : in.h / h;
        if (k < 1)
            k = 1;
        ow = w * k, oh = h * k;
        break;
    }
    default:
        break;
    }
    return kit_place(ow, oh, in, anchor, 0, 0);
}

UiRect kit_ds_screen(int anchor, int dx, int dy)
{
    return kit_place(KIT_DS_W, KIT_DS_H, kit_canvas(), anchor, dx, dy);
}

void kit_ds_pair(int gap, UiRect *main_screen, UiRect *sub_screen)
{
    if (gap < 0)
        gap = 0;
    if (gap > UI_W - 2 * KIT_DS_W)
        gap = UI_W - 2 * KIT_DS_W;
    UiRect both = kit_place(2 * KIT_DS_W + gap, KIT_DS_H, kit_canvas(), KIT_AT_CENTERED, 0, 0);
    if (main_screen)
        *main_screen = (UiRect){both.x, both.y, KIT_DS_W, KIT_DS_H};
    if (sub_screen)
        *sub_screen = (UiRect){both.x + KIT_DS_W + gap, both.y, KIT_DS_W, KIT_DS_H};
}

void kit_columns(UiRect in, int count, int gap, UiRect *out)
{
    if (count <= 0 || !out)
        return;
    long long w = ((long long)in.w - (long long)gap * (count - 1)) / count;
    if (w < 0)
        w = 0;
    for (int i = 0; i < count; i++) {
        long long x = in.x + i * (w + gap);
        out[i] = (UiRect){sat(x), in.y, sat(i == count - 1 ? (long long)in.x + in.w - x : w), in.h};
    }
    if (out[count - 1].w < 0)
        out[count - 1].w = 0;
}

void kit_rows(UiRect in, int count, int gap, UiRect *out)
{
    if (count <= 0 || !out)
        return;
    long long h = ((long long)in.h - (long long)gap * (count - 1)) / count;
    if (h < 0)
        h = 0;
    for (int i = 0; i < count; i++) {
        long long y = in.y + i * (h + gap);
        out[i] = (UiRect){in.x, sat(y), in.w, sat(i == count - 1 ? (long long)in.y + in.h - y : h)};
    }
    if (out[count - 1].h < 0)
        out[count - 1].h = 0;
}

void kit_split(UiRect in, int size, int from_far, int vertical, int gap, UiRect *part, UiRect *rest)
{
    int extent = vertical ? in.h : in.w;
    if (size < 0)
        size = 0;
    if (size > extent)
        size = extent;
    long long other = (long long)extent - size - gap;
    if (other < 0)
        other = 0;
    UiRect p = in, r = in;
    if (vertical) {
        p.h = size, r.h = sat(other);
        if (from_far)
            p.y = sat((long long)in.y + in.h - size);
        else
            r.y = sat((long long)in.y + size + gap);
    } else {
        p.w = size, r.w = sat(other);
        if (from_far)
            p.x = sat((long long)in.x + in.w - size);
        else
            r.x = sat((long long)in.x + size + gap);
    }
    if (part)
        *part = p;
    if (rest)
        *rest = r;
}

void kit_backdrop(Canvas *c, UiRect clip, UiRect area, const UiImage *img, KitBackdrop mode, int anchor,
                  KitPaint paint)
{
    if (!c || !img || !img->px || img->w <= 0 || img->h <= 0 || area.w <= 0 || area.h <= 0)
        return;
    clip = ui_rect_intersect(clip, area);
    UiRect whole = {0, 0, img->w, img->h};
    UiRect at = kit_place(img->w, img->h, area, anchor, 0, 0);
    switch (mode) {
    case KIT_BACKDROP_COVER:
        kit_blit(c, clip, kit_fit(img->w, img->h, area, KIT_FIT_COVER, anchor), img, whole, paint);
        break;
    case KIT_BACKDROP_CONTAIN:
        kit_blit(c, clip, kit_fit(img->w, img->h, area, KIT_FIT_CONTAIN, anchor), img, whole, paint);
        break;
    case KIT_BACKDROP_STRETCH:
        kit_blit(c, clip, area, img, whole, paint);
        break;
    case KIT_BACKDROP_TILE:
    case KIT_BACKDROP_MIRROR: {
        /* the tile grid passes through the anchored copy; only the copies
         * that meet the visible part of the area are drawn (the others
         * draw nothing, and a huge area would take billions of steps) */
        UiRect vis = ui_rect_intersect(ui_rect_intersect(clip, kit_canvas()), area);
        if (vis.w <= 0 || vis.h <= 0)
            break;
        long long w = img->w, h = img->h;
        long long i0 = ((long long)vis.x - at.x) / w, j0 = ((long long)vis.y - at.y) / h;
        if (at.x + i0 * w > vis.x)
            i0--;
        if (at.y + j0 * h > vis.y)
            j0--;
        for (long long j = j0; at.y + j * h < (long long)vis.y + vis.h; j++)
            for (long long i = i0; at.x + i * w < (long long)vis.x + vis.w; i++) {
                KitPaint p = paint;
                if (mode == KIT_BACKDROP_MIRROR)
                    p.flip ^= (i & 1 ? KIT_FLIP_X : 0) | (j & 1 ? KIT_FLIP_Y : 0);
                kit_blit(c, clip, (UiRect){(int)(at.x + i * w), (int)(at.y + j * h), img->w, img->h}, img, whole, p);
            }
        break;
    }
    case KIT_BACKDROP_EXTEND: {
        /* nine parts: the image, its edges run outward, its corner pixels */
        long long xs[4] = {area.x, at.x, (long long)at.x + img->w, (long long)area.x + area.w};
        long long ys[4] = {area.y, at.y, (long long)at.y + img->h, (long long)area.y + area.h};
        int sx[3] = {0, 0, img->w - 1}, sw[3] = {1, img->w, 1}, sy[3] = {0, 0, img->h - 1}, sh[3] = {1, img->h, 1};
        for (int j = 0; j < 3; j++)
            for (int i = 0; i < 3; i++) {
                UiRect dst = {sat(xs[i]), sat(ys[j]), sat(xs[i + 1] - xs[i]), sat(ys[j + 1] - ys[j])};
                if (dst.w > 0 && dst.h > 0)
                    kit_blit(c, clip, dst, img, (UiRect){sx[i], sy[j], sw[i], sh[j]}, paint);
            }
        break;
    }
    default:
        kit_blit(c, clip, at, img, whole, paint);
        break;
    }
}

/* ---------------------------------------------------------- soft extend */

/* The opaque mean colour of R's pixels (R inside the canvas), black when R
 * is empty (shell_kit.c:215-228). */
static unsigned int soft_average(const Canvas *c, int x0, int x1, int y0, int y1)
{
    unsigned long long sum[3] = {0, 0, 0}, n = 0;
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < UI_H; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < UI_W; x++) {
            unsigned int p = c->px[y][x];
            for (int k = 0; k < 3; k++)
                sum[k] += (p >> (8 * k)) & 255;
            n++;
        }
    if (!n)
        return UI_RGBA(0, 0, 0, 255);
    return UI_RGBA((unsigned int)(sum[0] / n), (unsigned int)(sum[1] / n), (unsigned int)(sum[2] / n), 255);
}

/* P opaque with its colour at KEEP / 255 (shell_kit.c:263-269). */
static unsigned int soft_faded(unsigned int p, unsigned int keep)
{
    unsigned int out = 255u << 24;
    for (int k = 0; k < 24; k += 8)
        out |= (((p >> k) & 255) * keep / 255) << k;
    return out;
}

/* shell_kit.c:230-259 on S, COLUMN inside the canvas */
static void soft_sides(Canvas *s, UiRect column, int band)
{
    enum { ROWS = 96 };
    static unsigned int left[UI_H], right[UI_H];
    for (int y = 0; y < UI_H; y++) {
        int y0 = y - ROWS / 2, y1 = y + ROWS / 2;
        if (y0 < column.y)
            y0 = column.y;
        if (y1 > column.y + column.h)
            y1 = column.y + column.h;
        if (y1 <= y0) {
            /* the window misses the column: its nearest row (the kit's) */
            y0 = y < column.y ? column.y : column.y + column.h - 1;
            y1 = y0 + 1;
        }
        left[y] = soft_average(s, column.x, column.x + band, y0, y1);
        right[y] = soft_average(s, column.x + column.w - band, column.x + column.w, y0, y1);
    }
    int r0 = column.x + column.w;
    for (int y = 0; y < UI_H; y++) {
        for (int x = 0; x < column.x; x++)
            s->px[y][x] = soft_faded(left[y], 115 + 140 * (unsigned int)x / (unsigned int)(column.x ? column.x : 1));
        for (int x = r0; x < UI_W; x++)
            s->px[y][x] = soft_faded(right[y], 115 + 140 * (unsigned int)(UI_W - 1 - x) /
                                                         (unsigned int)(UI_W - r0 > 1 ? UI_W - r0 - 1 : 1));
    }
}

/* shell_kit.c:271-293 on S, PICTURE inside the canvas */
static void soft_around(Canvas *s, UiRect picture)
{
    enum { BAND = 2, COLS = 96 };
    static unsigned int top[UI_W], bottom[UI_W];
    int y0 = picture.y, y1 = picture.y + picture.h;
    for (int x = picture.x; x < picture.x + picture.w; x++) {
        int x0 = x - COLS / 2, x1 = x + COLS / 2;
        if (x0 < picture.x)
            x0 = picture.x;
        if (x1 > picture.x + picture.w)
            x1 = picture.x + picture.w;
        top[x] = soft_average(s, x0, x1, y0, y0 + BAND);
        bottom[x] = soft_average(s, x0, x1, y1 - BAND, y1);
    }
    for (int x = picture.x; x < picture.x + picture.w; x++) {
        for (int y = 0; y < y0; y++)
            s->px[y][x] = soft_faded(top[x], 115 + 140 * (unsigned int)y / (unsigned int)(y0 > 1 ? y0 : 1));
        for (int y = y1; y < UI_H; y++)
            s->px[y][x] = soft_faded(bottom[x], 115 + 140 * (unsigned int)(UI_H - 1 - y) /
                                                       (unsigned int)(UI_H - y1 > 1 ? UI_H - y1 - 1 : 1));
    }
    soft_sides(s, (UiRect){picture.x, 0, picture.w, UI_H}, BAND);
}

void kit_extend_soft(Canvas *c, UiRect clip, UiRect content, int mode)
{
    static Canvas scratch;
    UiRect in = ui_rect_intersect(content, kit_canvas());
    clip = ui_rect_intersect(clip, kit_canvas());
    if (!c || in.w <= 0 || in.h <= 0 || clip.w <= 0 || clip.h <= 0)
        return;
    /* the whole canvas worked on a copy, so the part inside CLIP is the same
     * whatever CLIP is (the around pass samples what its first pass wrote) */
    memcpy(&scratch, c, sizeof scratch);
    if (mode == KIT_SOFT_AROUND)
        soft_around(&scratch, in);
    else
        soft_sides(&scratch, in, 16);
    for (int y = clip.y; y < clip.y + clip.h; y++)
        for (int x = clip.x; x < clip.x + clip.w; x++)
            if (!(x >= in.x && x < in.x + in.w && y >= in.y && y < in.y + in.h))
                c->px[y][x] = scratch.px[y][x];
}

int kit_slide_in(int elapsed, int rest_x, int w, int from_right, UiRect area, int speed, int delay)
{
    long long moving = (long long)elapsed - delay;
    if (moving < 0)
        moving = 0;
    if (speed <= 0)
        return rest_x;
    if (from_right) {
        long long x = (long long)area.x + area.w - (long long)speed * moving;
        return x < rest_x ? rest_x : (int)x;
    }
    long long x = (long long)area.x - w + (long long)speed * moving;
    return x > rest_x ? rest_x : sat(x);
}

int kit_slide_out(int elapsed, int rest_x, int w, int to_right, UiRect area, int speed)
{
    if (elapsed < 0)
        elapsed = 0;
    if (speed <= 0)
        return rest_x;
    if (to_right) {
        long long x = rest_x + (long long)speed * elapsed, end = (long long)area.x + area.w;
        return sat(x > end ? end : x);
    }
    long long x = rest_x - (long long)speed * elapsed, start = (long long)area.x - w;
    return sat(x < start ? start : x);
}

int kit_output_scale(int out_w, int out_h, UiRect *dst)
{
    int k = out_w / UI_W < out_h / UI_H ? out_w / UI_W : out_h / UI_H;
    if (k < 1)
        k = 1;
    if (dst)
        *dst = (UiRect){(int)(((long long)out_w - UI_W * k) / 2), (int)(((long long)out_h - UI_H * k) / 2), UI_W * k,
                        UI_H * k};
    return k;
}

int kit_canvas_write_png_scaled(const Canvas *c, UiRect r, int scale, const char *path)
{
    r = ui_rect_intersect(r, kit_canvas());
    if (!c || scale < 1 || scale > 16 || r.w <= 0 || r.h <= 0)
        return -1;
    KitBitmap b;
    if (kit_bitmap_new(&b, r.w * scale, r.h * scale) != 0)
        return -1;
    for (int y = 0; y < r.h * scale; y++)
        for (int x = 0; x < r.w * scale; x++)
            b.px[y * b.img.w + x] = c->px[r.y + y / scale][r.x + x / scale];
    int result = kit_write_png(&b.img, path);
    kit_bitmap_free(&b);
    return result;
}
