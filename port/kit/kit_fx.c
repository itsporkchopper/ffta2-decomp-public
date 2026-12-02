/* Screen effects: see kit_fx.h. Pixels are premultiplied RGBA8
 * (0xAABBGGRR), so every channel mixes the same way. */
#include "kit_fx.h"

#include <stdlib.h>
#include <string.h>

static UiRect bounds(UiRect clip, UiRect r)
{
    long long x0 = r.x, y0 = r.y, x1 = (long long)r.x + r.w, y1 = (long long)r.y + r.h;
    long long cx1 = (long long)clip.x + clip.w, cy1 = (long long)clip.y + clip.h;
    if (r.w <= 0 || r.h <= 0 || clip.w <= 0 || clip.h <= 0)
        return (UiRect){0, 0, 0, 0};
    if (x0 < clip.x)
        x0 = clip.x;
    if (y0 < clip.y)
        y0 = clip.y;
    if (x1 > cx1)
        x1 = cx1;
    if (y1 > cy1)
        y1 = cy1;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 > UI_W)
        x1 = UI_W;
    if (y1 > UI_H)
        y1 = UI_H;
    if (x1 <= x0 || y1 <= y0)
        return (UiRect){0, 0, 0, 0};
    return (UiRect){(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)};
}

static int clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

/* A toward B by T of 256, each channel. */
static unsigned int mix(unsigned int a, unsigned int b, int t)
{
    if (t <= 0)
        return a;
    if (t >= KIT_FX_ONE)
        return b;
    unsigned int out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        int x = (int)((a >> shift) & 0xff), y = (int)((b >> shift) & 0xff);
        out |= (unsigned int)(x + ((y - x) * t + (y > x ? 128 : -128)) / 256) << shift;
    }
    return out;
}

/* Every channel scaled by K of 256 (darken a premultiplied pixel, alpha kept). */
static unsigned int darken(unsigned int v, int k)
{
    unsigned int out = v & 0xff000000u;
    for (int shift = 0; shift < 24; shift += 8)
        out |= ((((v >> shift) & 0xff) * (unsigned int)k + 128) >> 8) << shift;
    return out;
}

void kit_fx_crossfade(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, int t)
{
    UiRect b = bounds(clip, r);
    if (!dst || !from || !to || b.w <= 0)
        return;
    t = clamp(t, 0, KIT_FX_ONE);
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++)
            dst->px[y][x] = mix(from->px[y][x], to->px[y][x], t);
}

void kit_fx_wipe(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, KitWipe direction, int soft,
                 int t)
{
    UiRect b = bounds(clip, r);
    if (!dst || !from || !to || b.w <= 0)
        return;
    t = clamp(t, 0, KIT_FX_ONE);
    soft = clamp(soft, 0, 256);
    int vertical = direction == KIT_WIPE_DOWN || direction == KIT_WIPE_UP;
    int reverse = direction == KIT_WIPE_LEFT || direction == KIT_WIPE_UP;
    long long span = vertical ? r.h : r.w;
    /* the edge runs from -soft to span, so both ends are clean */
    long long edge = (span + soft) * t / KIT_FX_ONE - soft;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long p = vertical ? (long long)y - r.y : (long long)x - r.x;
            if (reverse)
                p = span - 1 - p;
            /* TO where p is behind the edge, a ramp across the soft band */
            int k = p < edge ? KIT_FX_ONE : !soft || p >= edge + soft ? 0 : (int)((edge + soft - p) * KIT_FX_ONE / soft);
            dst->px[y][x] = mix(from->px[y][x], to->px[y][x], k);
        }
}

void kit_fx_iris(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, int cx, int cy, int t)
{
    UiRect b = bounds(clip, r);
    if (!dst || !from || !to || b.w <= 0)
        return;
    t = clamp(t, 0, KIT_FX_ONE);
    /* the radius that reaches R's farthest corner from the centre; sizes
     * are held to what squares safely */
    const long long reach = 1 << 20;
    cx = clamp(cx, -(int)reach, (int)reach), cy = clamp(cy, -(int)reach, (int)reach);
    long long far = 0;
    for (int k = 0; k < 4; k++) {
        long long dx = (k & 1 ? (long long)r.x + r.w : r.x) - cx, dy = (k & 2 ? (long long)r.y + r.h : r.y) - cy;
        dx = dx > reach ? reach : dx < -reach ? -reach : dx;
        dy = dy > reach ? reach : dy < -reach ? -reach : dy;
        long long d = dx * dx + dy * dy;
        if (d > far)
            far = d;
    }
    /* compare squared distances: radius = sqrt(far) * t / 256 */
    long long limit = far / 65536 * t * t + far % 65536 * t * t / 65536;
    if (t >= KIT_FX_ONE)
        limit = far + 1;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long dx = (long long)x - cx, dy = (long long)y - cy;
            dst->px[y][x] = t > 0 && dx * dx + dy * dy < limit ? to->px[y][x] : from->px[y][x];
        }
}

static void mosaic_from(Canvas *dst, UiRect b, UiRect r, const Canvas *src, int size)
{
    for (int y = b.y; y < b.y + b.h; y++) {
        long long sy = r.y + ((long long)y - r.y) / size * size;
        if (sy < 0)
            sy = 0;
        for (int x = b.x; x < b.x + b.w; x++) {
            long long sx = r.x + ((long long)x - r.x) / size * size;
            if (sx < 0)
                sx = 0;
            dst->px[y][x] = src->px[sy][sx];
        }
    }
}

void kit_fx_mosaic(Canvas *c, UiRect clip, UiRect r, int size)
{
    UiRect b = bounds(clip, r);
    if (!c || b.w <= 0 || size < 2)
        return;
    /* each block reads its own top-left pixel, which is written first with
     * its own value: in place is safe when rows and columns go forward */
    mosaic_from(c, b, r, c, size > 4096 ? 4096 : size);
}

void kit_fx_mosaic_between(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, int max_block,
                           int t)
{
    UiRect b = bounds(clip, r);
    if (!dst || !from || !to || b.w <= 0)
        return;
    t = clamp(t, 0, KIT_FX_ONE);
    max_block = clamp(max_block, 2, 256);
    const Canvas *src = t < KIT_FX_ONE / 2 ? from : to;
    int away = t < KIT_FX_ONE / 2 ? t : KIT_FX_ONE - t; /* 0..128 */
    int size = 1 + (max_block - 1) * away / (KIT_FX_ONE / 2);
    if (size < 2) {
        for (int y = b.y; y < b.y + b.h; y++)
            memmove(&dst->px[y][b.x], &src->px[y][b.x], (size_t)b.w * sizeof dst->px[0][0]);
        return;
    }
    mosaic_from(dst, b, r, src, size);
}

void kit_fx_blur(Canvas *c, UiRect clip, UiRect r, int radius, int passes)
{
    UiRect b = bounds(clip, r);
    /* the picture blurred is R on the canvas; only B of it is written */
    UiRect src = bounds((UiRect){0, 0, UI_W, UI_H}, r);
    if (!c || b.w <= 0 || radius < 1)
        return;
    radius = clamp(radius, 1, 32);
    passes = clamp(passes, 1, 3);
    size_t count = (size_t)src.w * src.h;
    unsigned int *work = malloc(count * sizeof *work), *line = malloc((size_t)(src.w > src.h ? src.w : src.h) * sizeof *line);
    if (!work || !line) {
        free(work);
        free(line);
        return;
    }
    for (int y = 0; y < src.h; y++)
        memcpy(work + (size_t)y * src.w, &c->px[src.y + y][src.x], (size_t)src.w * sizeof *work);
    int window = 2 * radius + 1;
    for (int pass = 0; pass < passes * 2; pass++) {
        int horizontal = !(pass & 1);
        int n = horizontal ? src.w : src.h, lines = horizontal ? src.h : src.w;
        size_t step = horizontal ? 1 : (size_t)src.w;
        for (int l = 0; l < lines; l++) {
            unsigned int *p = work + (horizontal ? (size_t)l * src.w : (size_t)l);
            unsigned int sum[4] = {0, 0, 0, 0};
            /* the window over i - radius .. i + radius, ends held at the edge */
            for (int k = -radius; k <= radius; k++) {
                unsigned int v = p[(size_t)clamp(k, 0, n - 1) * step];
                for (int ch = 0; ch < 4; ch++)
                    sum[ch] += (v >> (8 * ch)) & 0xff;
            }
            for (int i = 0; i < n; i++) {
                unsigned int out = 0;
                for (int ch = 0; ch < 4; ch++)
                    out |= ((sum[ch] + (unsigned int)window / 2) / (unsigned int)window) << (8 * ch);
                line[i] = out;
                unsigned int leave = p[(size_t)clamp(i - radius, 0, n - 1) * step];
                unsigned int enter = p[(size_t)clamp(i + radius + 1, 0, n - 1) * step];
                for (int ch = 0; ch < 4; ch++)
                    sum[ch] += ((enter >> (8 * ch)) & 0xff) - ((leave >> (8 * ch)) & 0xff);
            }
            for (int i = 0; i < n; i++)
                p[(size_t)i * step] = line[i];
        }
    }
    for (int y = b.y; y < b.y + b.h; y++)
        memcpy(&c->px[y][b.x], work + (size_t)(y - src.y) * src.w + (b.x - src.x), (size_t)b.w * sizeof *work);
    free(work);
    free(line);
}

void kit_fx_desaturate(Canvas *c, UiRect clip, UiRect r, int amount)
{
    UiRect b = bounds(clip, r);
    if (!c || b.w <= 0)
        return;
    amount = clamp(amount, 0, KIT_FX_ONE);
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            unsigned int v = c->px[y][x];
            /* luma weights 77, 150, 29 of 256; grey of a premultiplied pixel stays premultiplied */
            unsigned int grey = (77 * (v & 0xff) + 150 * ((v >> 8) & 0xff) + 29 * ((v >> 16) & 0xff) + 128) >> 8;
            c->px[y][x] = mix(v, (v & 0xff000000u) | grey << 16 | grey << 8 | grey, amount);
        }
}

void kit_fx_tint(Canvas *c, UiRect clip, UiRect r, unsigned int rgb, int amount)
{
    UiRect b = bounds(clip, r);
    if (!c || b.w <= 0)
        return;
    amount = clamp(amount, 0, KIT_FX_ONE);
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            unsigned int v = c->px[y][x], a = v >> 24, target = v & 0xff000000u;
            /* the colour at this pixel's coverage */
            for (int shift = 0; shift < 24; shift += 8)
                target |= ((((rgb >> shift) & 0xff) * a + 127) / 255) << shift;
            c->px[y][x] = mix(v, target, amount);
        }
}

void kit_fx_vignette(Canvas *c, UiRect clip, UiRect r, int inner, int strength)
{
    UiRect b = bounds(clip, r);
    if (!c || b.w <= 0)
        return;
    inner = clamp(inner, 0, 255);
    strength = clamp(strength, 0, KIT_FX_ONE);
    long long hw = r.w / 2 > 0 ? r.w / 2 : 1, hh = r.h / 2 > 0 ? r.h / 2 : 1;
    long long cx = (long long)r.x + r.w / 2, cy = (long long)r.y + r.h / 2;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            /* squared distance out, 256 at the edge's midpoint, 512 at a corner */
            long long nx = ((long long)x - cx) * 256 / hw, ny = ((long long)y - cy) * 256 / hh;
            long long d = (nx * nx + ny * ny) / 256, from = (long long)inner * inner / 256;
            if (d <= from)
                continue;
            long long k = (d - from) * strength / (512 - from);
            c->px[y][x] = darken(c->px[y][x], KIT_FX_ONE - (int)(k > strength ? strength : k));
        }
}

void kit_fx_scanlines(Canvas *c, UiRect clip, UiRect r, int strength)
{
    UiRect b = bounds(clip, r);
    if (!c || b.w <= 0)
        return;
    strength = clamp(strength, 0, KIT_FX_ONE);
    for (int y = b.y; y < b.y + b.h; y++) {
        if ((((long long)y - r.y) & 1) == 0)
            continue;
        for (int x = b.x; x < b.x + b.w; x++)
            c->px[y][x] = darken(c->px[y][x], KIT_FX_ONE - strength);
    }
}

/* SRC over DST, both premultiplied. */
static unsigned int over(unsigned int dst, unsigned int src)
{
    unsigned int a = src >> 24, out = 0;
    if (a == 0)
        return dst;
    if (a == 255)
        return src;
    for (int shift = 0; shift < 32; shift += 8) {
        unsigned int v = ((src >> shift) & 0xff) + ((((dst >> shift) & 0xff) * (255 - a) + 127) / 255);
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

/* COLOR at coverage A of 255. */
static unsigned int covered(unsigned int color, unsigned int a)
{
    unsigned int out = 0;
    for (int shift = 0; shift < 32; shift += 8)
        out |= ((((color >> shift) & 0xff) * a + 127) / 255) << shift;
    return out;
}

static int image_ok(const UiImage *img)
{
    return img && img->px && img->w > 0 && img->h > 0 && img->w <= 4096 && img->h <= 4096;
}

void kit_fx_shadow(Canvas *c, UiRect clip, int x, int y, const UiImage *img, int dx, int dy, int blur,
                   unsigned int color)
{
    if (!c || !image_ok(img))
        return;
    blur = clamp(blur, 0, 8);
    /* the shape's alpha with BLUR pixels of margin, box-blurred twice */
    int w = img->w + 2 * blur, h = img->h + 2 * blur;
    long long left = (long long)x + dx - blur, top = (long long)y + dy - blur;
    if (left > UI_W || top > UI_H || left + w < 0 || top + h < 0 || left < -100000 || top < -100000)
        return;
    UiRect b = bounds(clip, (UiRect){(int)left, (int)top, w, h});
    if (b.w <= 0)
        return;
    unsigned char *alpha = calloc((size_t)w * h, 1), *line = malloc((size_t)(w > h ? w : h));
    if (!alpha || !line) {
        free(alpha);
        free(line);
        return;
    }
    for (int j = 0; j < img->h; j++)
        for (int i = 0; i < img->w; i++)
            alpha[(size_t)(j + blur) * w + i + blur] = (unsigned char)(img->px[(size_t)j * img->w + i] >> 24);
    for (int pass = 0; blur > 0 && pass < 4; pass++) {
        int horizontal = !(pass & 1), n = horizontal ? w : h, lines = horizontal ? h : w, radius = (blur + 1) / 2;
        size_t step = horizontal ? 1 : (size_t)w;
        for (int l = 0; l < lines; l++) {
            unsigned char *p = alpha + (horizontal ? (size_t)l * w : (size_t)l);
            for (int i = 0; i < n; i++) {
                unsigned int sum = 0;
                for (int k = -radius; k <= radius; k++)
                    sum += i + k >= 0 && i + k < n ? p[(size_t)(i + k) * step] : 0;
                line[i] = (unsigned char)(sum / (unsigned int)(2 * radius + 1));
            }
            for (int i = 0; i < n; i++)
                p[(size_t)i * step] = line[i];
        }
    }
    for (int py = b.y; py < b.y + b.h; py++)
        for (int px = b.x; px < b.x + b.w; px++) {
            unsigned int a = alpha[(size_t)(py - (int)top) * w + (px - (int)left)];
            if (a)
                c->px[py][px] = over(c->px[py][px], covered(color, a));
        }
    free(alpha);
    free(line);
}

void kit_fx_outline(Canvas *c, UiRect clip, int x, int y, const UiImage *img, unsigned int color)
{
    if (!c || !image_ok(img) || x > UI_W || y > UI_H || x < -100000 || y < -100000)
        return;
    UiRect b = bounds(clip, (UiRect){x - 1, y - 1, img->w + 2, img->h + 2});
    for (int py = b.y; py < b.y + b.h; py++)
        for (int px = b.x; px < b.x + b.w; px++) {
            int ix = px - x, iy = py - y;
            unsigned int most = 0;
            for (int j = iy - 1; j <= iy + 1; j++)
                for (int i = ix - 1; i <= ix + 1; i++)
                    if (i >= 0 && j >= 0 && i < img->w && j < img->h) {
                        unsigned int a = img->px[(size_t)j * img->w + i] >> 24;
                        if (a > most)
                            most = a;
                    }
            if (most)
                c->px[py][px] = over(c->px[py][px], covered(color, most));
        }
}

void kit_fx_shake(int tick, int duration, int strength, int *dx, int *dy)
{
    int x = 0, y = 0;
    if (tick >= 0 && duration > 0 && tick < duration && strength > 0) {
        strength = clamp(strength, 0, 64);
        /* a fixed scramble of the tick, scaled down as the shake dies away */
        unsigned int h = (unsigned int)tick * 2654435761u;
        h ^= h >> 15;
        h *= 2246822519u;
        h ^= h >> 13;
        long long reach = (long long)strength * (duration - tick) / duration;
        if (reach < 1)
            reach = 1;
        x = (int)((long long)(h & 0xffff) * (2 * reach + 1) / 65536 - reach);
        y = (int)((long long)((h >> 16) & 0xffff) * (2 * reach + 1) / 65536 - reach);
    }
    if (dx)
        *dx = x;
    if (dy)
        *dy = y;
}

int kit_fx_flash(int tick, int duration, int peak)
{
    peak = clamp(peak, -16, 16);
    if (tick < 0 || duration <= 0 || tick >= duration)
        return 0;
    return (int)((long long)peak * (duration - tick) / duration);
}
