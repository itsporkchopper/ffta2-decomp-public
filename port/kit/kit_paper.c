/* Paper from a picture (kit_paper.h), after port/ui view_clan.c:125-209. */
#include "kit_paper.h"

#include <stdlib.h>

#include "kit_screen.h"

enum { PATCH_MAX = 256 };

static int channel(unsigned int p, int k)
{
    return (int)(p >> (8 * k)) & 255;
}

unsigned int kit_ring_mean(const UiImage *img, UiRect r, int ring)
{
    if (!img || !img->px || img->w <= 0 || img->h <= 0)
        return UI_RGBA(0, 0, 0, 255);
    UiRect in = ui_rect_intersect(r, (UiRect){0, 0, img->w, img->h});
    unsigned long long sum[3] = {0, 0, 0}, n = 0;
    for (int y = in.y; y < in.y + in.h; y++)
        for (int x = in.x; x < in.x + in.w; x++) {
            /* within RING of R's own edges (view_clan.c:141-142), in long long: R may be any rect */
            long long dx0 = (long long)x - r.x, dy0 = (long long)y - r.y;
            long long dx1 = (long long)r.x + r.w - 1 - x, dy1 = (long long)r.y + r.h - 1 - y;
            if (dx0 >= ring && dy0 >= ring && dx1 >= ring && dy1 >= ring)
                continue;
            unsigned int p = img->px[(size_t)y * img->w + x];
            for (int k = 0; k < 3; k++)
                sum[k] += (unsigned int)channel(p, k);
            n++;
        }
    if (!n)
        return UI_RGBA(0, 0, 0, 255);
    return UI_RGBA((unsigned int)(sum[0] / n), (unsigned int)(sum[1] / n), (unsigned int)(sum[2] / n), 255);
}

int kit_parchment(Canvas *c, UiRect clip, UiRect area, const UiImage *src, UiRect patch, unsigned int tone)
{
    if (!src || !src->px || src->w <= 0 || src->h <= 0)
        return -1;
    patch = ui_rect_intersect(patch, (UiRect){0, 0, src->w, src->h});
    if (patch.w > PATCH_MAX)
        patch.w = PATCH_MAX;
    if (patch.h > PATCH_MAX)
        patch.h = PATCH_MAX;
    if (patch.w <= 0 || patch.h <= 0)
        return -1;
    if (!c || area.w <= 0 || area.h <= 0)
        return 0;
    UiRect out = ui_rect_intersect(ui_rect_intersect(clip, kit_canvas()), area);
    if (out.w <= 0 || out.h <= 0)
        return 0;
    int pw = patch.w, ph = patch.h;
    int *grain = malloc((size_t)pw * ph * 3 * sizeof *grain);
    if (!grain)
        return -1;
    /* the grain: each texel less its 5 x 5 neighbourhood's mean (view_clan.c:154-162) */
    for (int y = 0; y < ph; y++)
        for (int x = 0; x < pw; x++)
            for (int k = 0; k < 3; k++) {
                int local = 0, n = 0;
                for (int dy = -2; dy <= 2; dy++)
                    for (int dx = -2; dx <= 2; dx++) {
                        int yy = y + dy, xx = x + dx;
                        if (yy < 0 || yy >= ph || xx < 0 || xx >= pw)
                            continue;
                        local += channel(src->px[(size_t)(patch.y + yy) * src->w + patch.x + xx], k);
                        n++;
                    }
                grain[((size_t)y * pw + x) * 3 + k] =
                    channel(src->px[(size_t)(patch.y + y) * src->w + patch.x + x], k) - local / n;
            }
    int mean[3] = {channel(tone, 0), channel(tone, 1), channel(tone, 2)};
    long long W = area.w, H = area.h;
    for (int y = out.y; y < out.y + out.h; y++) {
        long long ly = (long long)y - area.y; /* 0 .. H - 1 */
        long long ty = ly % (2LL * ph);
        ty = ty < ph ? ty : 2LL * ph - 1 - ty;
        long long dy = 2 * ly - H;
        for (int x = out.x; x < out.x + out.w; x++) {
            long long lx = (long long)x - area.x;
            long long tx = lx % (2LL * pw);
            tx = tx < pw ? tx : 2LL * pw - 1 - tx;
            /* 100% at the centre, 62% in the corners (view_clan.c:171-172): keep = 256 - 96 (dx^2 + dy^2) /
             * (2 H^2), dx scaled to H; in 128 bits, as AREA may be any size */
            long long dx = (2 * lx - W) * H / W;
            unsigned __int128 d2 = (unsigned __int128)(dx * dx) + (unsigned __int128)(dy * dy);
            int keep = 256 - (int)(d2 * 96 / ((unsigned __int128)(2 * H) * (unsigned __int128)H));
            unsigned int px = 0xff000000u;
            const int *g = &grain[((size_t)ty * pw + (size_t)tx) * 3];
            for (int k = 0; k < 3; k++) {
                int v = mean[k] * keep / 256 + g[k];
                px |= (unsigned int)(v < 0 ? 0 : v > 255 ? 255 : v) << (8 * k);
            }
            c->px[y][x] = px;
        }
    }
    free(grain);
    return 0;
}

void kit_feather(Canvas *c, UiRect clip, int x, int y, const UiImage *img, UiRect src, int feather)
{
    if (!c || !img || !img->px || img->w <= 0 || img->h <= 0)
        return;
    if (src.w == 0 || src.h == 0)
        src = (UiRect){0, 0, img->w, img->h};
    if (src.x < 0 || src.y < 0 || src.w <= 0 || src.h <= 0 || (long long)src.x + src.w > img->w ||
        (long long)src.y + src.h > img->h)
        return;
    UiRect out = ui_rect_intersect(ui_rect_intersect(clip, kit_canvas()), (UiRect){x, y, src.w, src.h});
    for (int ty = out.y; ty < out.y + out.h; ty++)
        for (int tx = out.x; tx < out.x + out.w; tx++) {
            int sx = (int)((long long)tx - x), sy = (int)((long long)ty - y);
            /* the distance to SRC's nearest edge (view_clan.c:200-203) */
            int e = sx < sy ? sx : sy;
            if (src.w - 1 - sx < e)
                e = src.w - 1 - sx;
            if (src.h - 1 - sy < e)
                e = src.h - 1 - sy;
            unsigned int a = feather <= 0 || e >= feather ? 256u : 256u * (unsigned int)e / (unsigned int)feather;
            unsigned int p = img->px[(size_t)(src.y + sy) * img->w + src.x + sx], q = c->px[ty][tx];
            unsigned int pa = p >> 24, o = 0;
            /* (p a + q (256 - a)) / 256 for an opaque P, as view_clan.c:204-206;
             * premultiplied source-over at coverage a / 256 for any P */
            for (int k = 0; k < 4; k++)
                o |= (((unsigned int)channel(p, k) * a * 255u + (unsigned int)channel(q, k) * (65280u - pa * a)) /
                      65280u)
                     << (8 * k);
            c->px[ty][tx] = o;
        }
}
