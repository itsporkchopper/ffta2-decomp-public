#include "kit_draw.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

/* V clamped to int: a coordinate that far out is off the canvas either way. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

static unsigned int ch(unsigned int c, int shift)
{
    return (c >> shift) & 255;
}

static unsigned int mul255(unsigned int a, unsigned int b)
{
    return (a * b + 127) / 255;
}

unsigned int kit_rgba(int r, int g, int b, int a)
{
    unsigned int ua = (unsigned int)(a < 0 ? 0 : a > 255 ? 255 : a);
    return UI_RGBA(mul255((unsigned int)r & 255, ua), mul255((unsigned int)g & 255, ua),
                   mul255((unsigned int)b & 255, ua), ua);
}

unsigned int kit_fade(unsigned int c, int alpha)
{
    if (alpha >= 255)
        return c;
    if (alpha <= 0)
        return 0;
    unsigned int a = (unsigned int)alpha;
    return UI_RGBA(mul255(ch(c, 0), a), mul255(ch(c, 8), a), mul255(ch(c, 16), a), mul255(ch(c, 24), a));
}

unsigned int kit_tint(unsigned int c, unsigned int tint)
{
    if (tint == 0xffffffffu)
        return c;
    unsigned int ta = ch(tint, 24);
    return UI_RGBA(mul255(mul255(ch(c, 0), ch(tint, 0)), ta), mul255(mul255(ch(c, 8), ch(tint, 8)), ta),
                   mul255(mul255(ch(c, 16), ch(tint, 16)), ta), mul255(ch(c, 24), ta));
}

/* canvas.c's source-over. */
static unsigned int over(unsigned int dst, unsigned int src)
{
    unsigned int a = src >> 24;
    if (a == 255)
        return src;
    if (src == 0)
        return dst;
    unsigned int inv = 255 - a, out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        unsigned int v = ch(src, shift) + (ch(dst, shift) * inv + 127) / 255;
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

static UiRect clip_canvas(UiRect clip)
{
    return ui_rect_intersect(clip, KIT_ALL);
}

static unsigned int shade(unsigned int texel, KitPaint p)
{
    return kit_fade(kit_tint(texel, p.tint), p.alpha);
}

void kit_blit(Canvas *c, UiRect clip, UiRect dst, const UiImage *img, UiRect src, KitPaint paint)
{
    if (!c || !img || !img->px || dst.w <= 0 || dst.h <= 0 || paint.alpha <= 0)
        return;
    if (src.w == 0 || src.h == 0)
        src = (UiRect){0, 0, img->w, img->h};
    if (src.x < 0 || src.y < 0 || src.w <= 0 || src.h <= 0 || (long long)src.x + src.w > img->w ||
        (long long)src.y + src.h > img->h)
        return;
    UiRect t = ui_rect_intersect(clip_canvas(clip), dst);
    int plain = paint.tint == 0xffffffffu && paint.alpha >= 255;
    for (int y = t.y; y < t.y + t.h; y++) {
        /* the texel under the pixel's centre: floor((2i + 1) * s / (2d)) */
        int v = (int)(((2LL * ((long long)y - dst.y) + 1) * src.h) / (2LL * dst.h));
        if (paint.flip & KIT_FLIP_Y)
            v = src.h - 1 - v;
        const unsigned int *row = img->px + (size_t)(src.y + v) * img->w + src.x;
        for (int x = t.x; x < t.x + t.w; x++) {
            int u = (int)(((2LL * ((long long)x - dst.x) + 1) * src.w) / (2LL * dst.w));
            if (paint.flip & KIT_FLIP_X)
                u = src.w - 1 - u;
            unsigned int texel = row[u];
            if (!texel)
                continue;
            c->px[y][x] = over(c->px[y][x], plain ? texel : shade(texel, paint));
        }
    }
}

void kit_image(Canvas *c, UiRect clip, int x, int y, const UiImage *img, KitPaint paint)
{
    if (img)
        kit_blit(c, clip, (UiRect){x, y, img->w, img->h}, img, (UiRect){0, 0, img->w, img->h}, paint);
}

void kit_image_centered(Canvas *c, UiRect clip, UiRect r, const UiImage *img, KitPaint paint)
{
    if (img)
        kit_image(c, clip, sat(r.x + ((long long)r.w - img->w) / 2), sat(r.y + ((long long)r.h - img->h) / 2), img,
                  paint);
}

/* SRC repeated over DST from DST's top-left: only the copies that meet
 * the clip, so a huge DST costs no more than the canvas. */
static void tile(Canvas *c, UiRect clip, UiRect dst, const UiImage *img, UiRect src, KitPaint paint)
{
    if (src.w <= 0 || src.h <= 0)
        return;
    clip = ui_rect_intersect(clip_canvas(clip), dst);
    if (clip.w <= 0 || clip.h <= 0)
        return;
    long long y0 = dst.y + ((long long)clip.y - dst.y) / src.h * src.h;
    long long x0 = dst.x + ((long long)clip.x - dst.x) / src.w * src.w;
    for (long long y = y0; y < (long long)clip.y + clip.h; y += src.h)
        for (long long x = x0; x < (long long)clip.x + clip.w; x += src.w)
            kit_blit(c, clip, (UiRect){(int)x, (int)y, src.w, src.h}, img, src, paint);
}

static int fits(long long v)
{
    return v >= INT_MIN && v <= INT_MAX;
}

void kit_nine(Canvas *c, UiRect clip, UiRect dst, const UiImage *img, UiRect src, int b, int mode, KitPaint paint)
{
    if (!img || b < 0 || src.w < 2LL * b || src.h < 2LL * b)
        return;
    int l = mode & KIT_NINE_OPEN_LEFT ? 0 : b, r = mode & KIT_NINE_OPEN_RIGHT ? 0 : b;
    int t = mode & KIT_NINE_OPEN_TOP ? 0 : b, bt = mode & KIT_NINE_OPEN_BOTTOM ? 0 : b;
    if (dst.w < (long long)l + r || dst.h < (long long)t + bt)
        return;
    long long sx[3] = {src.x, (long long)src.x + b, (long long)src.x + src.w - b};
    long long sy[3] = {src.y, (long long)src.y + b, (long long)src.y + src.h - b};
    long long sw[3] = {b, src.w - 2LL * b, b}, sh[3] = {b, src.h - 2LL * b, b};
    long long dx[3] = {dst.x, (long long)dst.x + l, (long long)dst.x + dst.w - r};
    long long dy[3] = {dst.y, (long long)dst.y + t, (long long)dst.y + dst.h - bt};
    long long dw[3] = {l, (long long)dst.w - l - r, r}, dh[3] = {t, (long long)dst.h - t - bt, bt};
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 3; i++) {
            if (dw[i] <= 0 || dh[j] <= 0 || sw[i] <= 0 || sh[j] <= 0)
                continue;
            if (i == 1 && j == 1 && (mode & KIT_NINE_NO_CENTER))
                continue;
            /* a piece whose place does not fit an int is off the canvas */
            if (!fits(sx[i]) || !fits(sy[j]) || !fits(dx[i]) || !fits(dy[j]))
                continue;
            UiRect d = {(int)dx[i], (int)dy[j], (int)dw[i], (int)dh[j]};
            UiRect s = {(int)sx[i], (int)sy[j], (int)sw[i], (int)sh[j]};
            if ((i == 1 || j == 1) && (mode & KIT_NINE_STRETCH))
                kit_blit(c, clip, d, img, s, paint);
            else
                tile(c, clip, d, img, s, paint);
        }
}

void kit_fill(Canvas *c, UiRect clip, UiRect r, unsigned int rgba)
{
    if (!c || !rgba)
        return;
    r = ui_rect_intersect(clip_canvas(clip), r);
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++)
            c->px[y][x] = over(c->px[y][x], rgba);
}

void kit_outline(Canvas *c, UiRect clip, UiRect r, int t, unsigned int rgba)
{
    if (t <= 0 || r.w <= 0 || r.h <= 0)
        return;
    if (2LL * t >= r.w || 2LL * t >= r.h) {
        kit_fill(c, clip, r, rgba);
        return;
    }
    int inner = r.h - 2 * t; /* 2t < r.h here */
    kit_fill(c, clip, (UiRect){r.x, r.y, r.w, t}, rgba);
    kit_fill(c, clip, (UiRect){r.x, sat((long long)r.y + r.h - t), r.w, t}, rgba);
    kit_fill(c, clip, (UiRect){r.x, sat((long long)r.y + t), t, inner}, rgba);
    kit_fill(c, clip, (UiRect){sat((long long)r.x + r.w - t), sat((long long)r.y + t), t, inner}, rgba);
}

void kit_gradient(Canvas *c, UiRect clip, UiRect r, unsigned int from, unsigned int to, int horizontal, int quantize)
{
    int n = horizontal ? r.w : r.h;
    if (!c || n <= 0)
        return;
    /* only the rows (columns) that meet the clip: the others draw nothing,
     * and a huge R would take forever */
    UiRect vis = ui_rect_intersect(clip_canvas(clip), r);
    if (vis.w <= 0 || vis.h <= 0)
        return;
    long long first = horizontal ? (long long)vis.x - r.x : (long long)vis.y - r.y;
    long long last = first + (horizontal ? vis.w : vis.h);
    for (long long i = first; i < last; i++) {
        unsigned int col = 0;
        for (int shift = 0; shift < 32; shift += 8) {
            int a = (int)ch(from, shift), b = (int)ch(to, shift);
            int v = n > 1 ? (int)(a + (long long)(b - a) * i / (n - 1)) : a;
            if (quantize && shift < 24) {
                v >>= 3;
                v = v << 3 | v >> 2;
            }
            col |= (unsigned int)v << shift;
        }
        /* quantizing colour below a partial alpha could leave colour > alpha */
        if (quantize)
            for (int shift = 0; shift < 24; shift += 8)
                if (ch(col, shift) > ch(col, 24))
                    col = (col & ~(255u << shift)) | ch(col, 24) << shift;
        UiRect line = horizontal ? (UiRect){(int)(r.x + i), r.y, 1, r.h} : (UiRect){r.x, (int)(r.y + i), r.w, 1};
        kit_fill(c, clip, line, col);
    }
}

void kit_line(Canvas *c, UiRect clip, int x0, int y0, int x1, int y1, unsigned int rgba)
{
    if (!c)
        return;
    clip = clip_canvas(clip);
    if (clip.w <= 0 || clip.h <= 0)
        return;
    long long ax = x0, ay = y0, bx = x1, by = y1;
    /* A line longer than this is first cut to the clip (Liang-Barsky, with
     * a pixel to spare): stepping billions of pixels off the canvas would
     * hang. Shorter lines are stepped whole, exactly as before. */
    const long long far = 1LL << 22;
    if (llabs(bx - ax) > far || llabs(by - ay) > far) {
        double t0 = 0, t1 = 1, ddx = (double)(bx - ax), ddy = (double)(by - ay);
        double p[4] = {-ddx, ddx, -ddy, ddy};
        double q[4] = {(double)ax - (clip.x - 1.0), (double)clip.x + clip.w - (double)ax, (double)ay - (clip.y - 1.0),
                       (double)clip.y + clip.h - (double)ay};
        for (int k = 0; k < 4; k++) {
            if (p[k] == 0) {
                if (q[k] < 0)
                    return;
                continue;
            }
            double t = q[k] / p[k];
            if (p[k] < 0) {
                if (t > t1)
                    return;
                if (t > t0)
                    t0 = t;
            } else {
                if (t < t0)
                    return;
                if (t < t1)
                    t1 = t;
            }
        }
        double fx0 = ax + t0 * ddx, fy0 = ay + t0 * ddy, fx1 = ax + t1 * ddx, fy1 = ay + t1 * ddy;
        ax = (long long)(fx0 < 0 ? fx0 - 0.5 : fx0 + 0.5), ay = (long long)(fy0 < 0 ? fy0 - 0.5 : fy0 + 0.5);
        bx = (long long)(fx1 < 0 ? fx1 - 0.5 : fx1 + 0.5), by = (long long)(fy1 < 0 ? fy1 - 0.5 : fy1 + 0.5);
    }
    long long dx = llabs(bx - ax), dy = -llabs(by - ay), sx = ax < bx ? 1 : -1, sy = ay < by ? 1 : -1, err = dx + dy;
    for (long long guard = 0; guard < 4LL * (UI_W + UI_H) + dx - dy; guard++) {
        if (ax >= clip.x && ay >= clip.y && ax < clip.x + clip.w && ay < clip.y + clip.h)
            c->px[ay][ax] = over(c->px[ay][ax], rgba);
        if (ax == bx && ay == by)
            break;
        long long e2 = 2 * err;
        if (e2 >= dy)
            err += dy, ax += sx;
        if (e2 <= dx)
            err += dx, ay += sy;
    }
}

void kit_dim(Canvas *c, UiRect clip, UiRect r, int alpha)
{
    kit_fill(c, clip, r, UI_RGBA(0, 0, 0, alpha < 0 ? 0 : alpha > 255 ? 255 : alpha));
}

void kit_brightness(Canvas *c, UiRect clip, UiRect r, int level)
{
    if (!c || level == 0)
        return;
    if (level < -16)
        level = -16;
    if (level > 16)
        level = 16;
    r = ui_rect_intersect(clip_canvas(clip), r);
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++) {
            unsigned int p = c->px[y][x], a = p >> 24, out = a << 24;
            for (int shift = 0; shift < 24; shift += 8) {
                int v = (int)ch(p, shift);
                /* toward the pixel's own coverage for white, so a
                 * premultiplied pixel stays valid */
                v = level < 0 ? v + v * level / 16 : v + ((int)a - v) * level / 16;
                out |= (unsigned int)v << shift;
            }
            c->px[y][x] = out;
        }
}

void kit_layer(Canvas *dst, UiRect r, const Canvas *src, int alpha)
{
    if (!dst || !src || alpha <= 0)
        return;
    r = clip_canvas(r);
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++) {
            unsigned int s = src->px[y][x];
            if (s)
                dst->px[y][x] = over(dst->px[y][x], kit_fade(s, alpha));
        }
}

int kit_bitmap_new(KitBitmap *b, int w, int h)
{
    if (!b)
        return -1;
    *b = (KitBitmap){{0, 0, NULL}, NULL};
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096)
        return -1;
    b->px = calloc((size_t)w * h, sizeof *b->px);
    if (!b->px)
        return -1;
    b->img = (UiImage){w, h, b->px};
    return 0;
}

void kit_bitmap_free(KitBitmap *b)
{
    if (!b)
        return;
    free(b->px);
    *b = (KitBitmap){{0, 0, NULL}, NULL};
}

int kit_bitmap_from(KitBitmap *b, const UiImage *img, UiRect src, KitPaint paint)
{
    if (!b)
        return -1;
    *b = (KitBitmap){{0, 0, NULL}, NULL};
    if (!img || !img->px)
        return -1;
    if (src.w == 0 || src.h == 0)
        src = (UiRect){0, 0, img->w, img->h};
    if (src.x < 0 || src.y < 0 || src.w <= 0 || src.h <= 0 || (long long)src.x + src.w > img->w ||
        (long long)src.y + src.h > img->h)
        return -1;
    if (kit_bitmap_new(b, src.w, src.h) != 0)
        return -1;
    for (int y = 0; y < src.h; y++)
        for (int x = 0; x < src.w; x++) {
            int u = paint.flip & KIT_FLIP_X ? src.w - 1 - x : x, v = paint.flip & KIT_FLIP_Y ? src.h - 1 - y : y;
            b->px[(size_t)y * src.w + x] = shade(img->px[(size_t)(src.y + v) * img->w + src.x + u], paint);
        }
    return 0;
}

int kit_bitmap_grab(KitBitmap *b, const Canvas *c, UiRect r)
{
    if (!b)
        return -1;
    *b = (KitBitmap){{0, 0, NULL}, NULL};
    r = clip_canvas(r);
    if (!c || kit_bitmap_new(b, r.w, r.h) != 0)
        return -1;
    for (int y = 0; y < r.h; y++)
        memcpy(b->px + (size_t)y * r.w, &c->px[r.y + y][r.x], (size_t)r.w * sizeof *b->px);
    return 0;
}

static void put32(unsigned char *p, unsigned int v)
{
    p[0] = v >> 24, p[1] = v >> 16, p[2] = v >> 8, p[3] = v;
}

static int chunk(FILE *f, const char *type, const unsigned char *data, unsigned int size)
{
    unsigned char head[8], tail[4];
    put32(head, size);
    memcpy(head + 4, type, 4);
    unsigned long crc = crc32(0, head + 4, 4);
    if (size)
        crc = crc32(crc, data, size);
    put32(tail, (unsigned int)crc);
    return fwrite(head, 1, 8, f) == 8 && (!size || fwrite(data, 1, size, f) == size) && fwrite(tail, 1, 4, f) == 4;
}

int kit_write_png(const UiImage *img, const char *path)
{
    if (!img || !img->px || img->w <= 0 || img->h <= 0 || !path)
        return -1;
    size_t raw_size = (size_t)img->h * (1 + (size_t)img->w * 4);
    unsigned char *raw = malloc(raw_size);
    uLongf packed_size = compressBound(raw_size);
    unsigned char *packed = malloc(packed_size);
    if (!raw || !packed) {
        free(raw);
        free(packed);
        return -1;
    }
    unsigned char *p = raw;
    for (int y = 0; y < img->h; y++) {
        *p++ = 0;
        for (int x = 0; x < img->w; x++) {
            unsigned int v = img->px[(size_t)y * img->w + x], a = v >> 24;
            for (int shift = 0; shift < 24; shift += 8) {
                unsigned int k = ch(v, shift);
                k = a ? (k * 255 + a / 2) / a : 0;
                *p++ = (unsigned char)(k > 255 ? 255 : k);
            }
            *p++ = (unsigned char)a;
        }
    }
    int ok = compress2(packed, &packed_size, raw, raw_size, 6) == Z_OK;
    FILE *f = ok ? fopen(path, "wb") : NULL;
    if (f) {
        static const unsigned char signature[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
        unsigned char header[13] = {0};
        put32(header, (unsigned int)img->w);
        put32(header + 4, (unsigned int)img->h);
        header[8] = 8;
        header[9] = 6;
        ok = fwrite(signature, 1, 8, f) == 8 && chunk(f, "IHDR", header, 13) &&
             chunk(f, "IDAT", packed, (unsigned int)packed_size) && chunk(f, "IEND", NULL, 0);
        ok = fclose(f) == 0 && ok;
    } else
        ok = 0;
    free(raw);
    free(packed);
    return ok ? 0 : -1;
}

int kit_canvas_write_png(const Canvas *c, UiRect r, const char *path)
{
    KitBitmap b;
    if (kit_bitmap_grab(&b, c, r) != 0)
        return -1;
    int rc = kit_write_png(&b.img, path);
    kit_bitmap_free(&b);
    return rc;
}

UiRect kit_opaque_bounds(const UiImage *img, UiRect src)
{
    UiRect none = {0, 0, 0, 0};
    if (!img || !img->px)
        return none;
    if (src.w == 0 || src.h == 0)
        src = (UiRect){0, 0, img->w, img->h};
    src = ui_rect_intersect(src, (UiRect){0, 0, img->w, img->h});
    int x0 = src.x + src.w, y0 = src.y + src.h, x1 = src.x - 1, y1 = src.y - 1;
    for (int y = src.y; y < src.y + src.h; y++)
        for (int x = src.x; x < src.x + src.w; x++)
            if (img->px[(size_t)y * img->w + x] >> 24) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
    if (x1 < x0 || y1 < y0)
        return none;
    return (UiRect){x0, y0, x1 - x0 + 1, y1 - y0 + 1};
}
