#include "canvas.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

UiRect ui_rect_intersect(UiRect a, UiRect b)
{
    /* edges in long long: x + w can pass INT_MAX */
    int x0 = a.x > b.x ? a.x : b.x, y0 = a.y > b.y ? a.y : b.y;
    long long ax1 = (long long)a.x + a.w, bx1 = (long long)b.x + b.w;
    long long ay1 = (long long)a.y + a.h, by1 = (long long)b.y + b.h;
    long long x1 = ax1 < bx1 ? ax1 : bx1, y1 = ay1 < by1 ? ay1 : by1;
    if (x1 <= x0 || y1 <= y0)
        return (UiRect){x0, y0, 0, 0};
    long long w = x1 - x0, h = y1 - y0;
    return (UiRect){x0, y0, w > INT_MAX ? INT_MAX : (int)w, h > INT_MAX ? INT_MAX : (int)h};
}

static const UiRect whole = {0, 0, UI_W, UI_H};

/* source-over, premultiplied, per channel rounded as (x * a + 127) / 255 */
static unsigned int over(unsigned int dst, unsigned int src)
{
    unsigned int a = src >> 24;
    if (a == 255)
        return src;
    if (a == 0 && (src & 0xffffff) == 0)
        return dst;
    unsigned int inv = 255 - a, out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        unsigned int d = (dst >> shift) & 255, s = (src >> shift) & 255;
        unsigned int v = s + (d * inv + 127) / 255;
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

void canvas_clear(Canvas *c, unsigned int rgba)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            c->px[y][x] = rgba;
}

void canvas_fill(Canvas *c, UiRect r, unsigned int rgba)
{
    r = ui_rect_intersect(r, whole);
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++)
            c->px[y][x] = over(c->px[y][x], rgba);
}

void canvas_blit(Canvas *c, UiRect clip, int x, int y, const UiImage *img, UiRect src)
{
    if (!img || !img->px)
        return;
    src = ui_rect_intersect(src, (UiRect){0, 0, img->w, img->h});
    UiRect target = ui_rect_intersect(ui_rect_intersect(clip, whole), (UiRect){x, y, src.w, src.h});
    for (int ty = target.y; ty < target.y + target.h; ty++) {
        const unsigned int *row = img->px + (size_t)(src.y + ty - y) * img->w + src.x - x;
        for (int tx = target.x; tx < target.x + target.w; tx++)
            c->px[ty][tx] = over(c->px[ty][tx], row[tx]);
    }
}

/* Tile SRC over DST starting at DST's top-left. */
static void tile(Canvas *c, UiRect dst, const UiImage *img, UiRect src)
{
    if (src.w <= 0 || src.h <= 0)
        return;
    for (int y = dst.y; y < dst.y + dst.h; y += src.h)
        for (int x = dst.x; x < dst.x + dst.w; x += src.w)
            canvas_blit(c, dst, x, y, img, src);
}

void canvas_nine(Canvas *c, UiRect dst, const UiImage *img, UiRect src, int b)
{
    if (dst.w < 2 * b || dst.h < 2 * b || src.w < 2 * b || src.h < 2 * b)
        return;
    int sw = src.w - 2 * b, sh = src.h - 2 * b, dw = dst.w - 2 * b, dh = dst.h - 2 * b;
    int sx[3] = {src.x, src.x + b, src.x + src.w - b}, sy[3] = {src.y, src.y + b, src.y + src.h - b};
    int dx[3] = {dst.x, dst.x + b, dst.x + dst.w - b}, dy[3] = {dst.y, dst.y + b, dst.y + dst.h - b};
    int sws[3] = {b, sw, b}, shs[3] = {b, sh, b}, dws[3] = {b, dw, b}, dhs[3] = {b, dh, b};
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 3; i++)
            tile(c, (UiRect){dx[i], dy[j], dws[i], dhs[j]}, img, (UiRect){sx[i], sy[j], sws[i], shs[j]});
}

void canvas_dim(Canvas *c, UiRect r, int alpha)
{
    canvas_fill(c, r, UI_RGBA(0, 0, 0, alpha < 0 ? 0 : alpha > 255 ? 255 : alpha));
}

void canvas_save(const Canvas *c, UiRect r, unsigned int *saved)
{
    r = ui_rect_intersect(r, (UiRect){0, 0, UI_W, UI_H});
    for (int y = 0; y < r.h; y++)
        for (int x = 0; x < r.w; x++)
            saved[y * r.w + x] = c->px[r.y + y][r.x + x];
}

void canvas_mix_saved(Canvas *c, UiRect r, const unsigned int *saved, int alpha)
{
    r = ui_rect_intersect(r, (UiRect){0, 0, UI_W, UI_H});
    unsigned int a = alpha < 0 ? 0 : alpha > 255 ? 255 : (unsigned int)alpha;
    for (int y = 0; y < r.h; y++)
        for (int x = 0; x < r.w; x++) {
            unsigned int now = c->px[r.y + y][r.x + x], was = saved[y * r.w + x], out = 0;
            for (int k = 0; k < 32; k += 8) {
                unsigned int n = (now >> k) & 255, w = (was >> k) & 255;
                out |= ((n * a + w * (255 - a) + 127) / 255) << k;
            }
            c->px[r.y + y][r.x + x] = out;
        }
}

unsigned int ui_rgb555(unsigned int bgr555)
{
    unsigned int r = bgr555 & 31, g = (bgr555 >> 5) & 31, b = (bgr555 >> 10) & 31;
    /* compose_rgb6 doubles each channel; gpu2d_screens_rgb widens 6 to 8 bits */
    r = r << 3 | r >> 3;
    g = g << 3 | g >> 3;
    b = b << 3 | b >> 3;
    return UI_RGBA(r, g, b, 255);
}

static void put32(unsigned char *p, unsigned int v)
{
    p[0] = v >> 24, p[1] = v >> 16, p[2] = v >> 8, p[3] = v;
}

static int chunk(FILE *f, const char *type, const unsigned char *data, unsigned int size)
{
    unsigned char head[8];
    put32(head, size);
    memcpy(head + 4, type, 4);
    unsigned long crc = crc32(0, head + 4, 4);
    crc = crc32(crc, data, size);
    unsigned char tail[4];
    put32(tail, (unsigned int)crc);
    return fwrite(head, 1, 8, f) == 8 && (!size || fwrite(data, 1, size, f) == size) && fwrite(tail, 1, 4, f) == 4;
}

/* Pixels are written as stored; a finished canvas is opaque, where
 * premultiplied and straight agree. */
int canvas_write_png(const Canvas *c, const char *path)
{
    size_t raw_size = (size_t)UI_H * (1 + UI_W * 4);
    unsigned char *raw = malloc(raw_size);
    uLongf packed_size = compressBound(raw_size);
    unsigned char *packed = malloc(packed_size);
    if (!raw || !packed) {
        free(raw);
        free(packed);
        return -1;
    }
    unsigned char *p = raw;
    for (int y = 0; y < UI_H; y++) {
        *p++ = 0;
        for (int x = 0; x < UI_W; x++) {
            unsigned int v = c->px[y][x];
            *p++ = v, *p++ = v >> 8, *p++ = v >> 16, *p++ = v >> 24;
        }
    }
    int ok = compress2(packed, &packed_size, raw, raw_size, 6) == Z_OK;
    FILE *f = ok ? fopen(path, "wb") : NULL;
    if (f) {
        static const unsigned char signature[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
        unsigned char header[13] = {0};
        put32(header, UI_W);
        put32(header + 4, UI_H);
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
