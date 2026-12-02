/* Screen effects (kit_fx.h). Pure pixel work: no ROM. Writes a sheet of
 * the effects to OUT_DIR/fx.png. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit_fx.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 30) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static Canvas from, to, a, b, keep;
static unsigned int seed = 0x2545f491u;

static unsigned int rnd(void)
{
    seed ^= seed << 13, seed ^= seed >> 17, seed ^= seed << 5;
    return seed;
}

/* Premultiplied noise with some clear and some translucent pixels. */
static void noise(Canvas *c)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int v = rnd(), alpha = (v >> 24) % 3 == 0 ? 255 : (v >> 24), out = alpha << 24;
            for (int shift = 0; shift < 24; shift += 8)
                out |= (((v >> shift) & 0xff) * alpha / 255) << shift;
            c->px[y][x] = (v & 7) == 0 ? 0 : out;
        }
}

static void picture(Canvas *c, unsigned int base)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            c->px[y][x] = 0xff000000u | ((unsigned int)(x * 255 / UI_W) << 16) | ((unsigned int)(y * 255 / UI_H) << 8) | (base & 0xff);
}

static int outside_same(const Canvas *x, const Canvas *y, UiRect r)
{
    for (int j = 0; j < UI_H; j++)
        for (int i = 0; i < UI_W; i++)
            if ((i < r.x || i >= r.x + r.w || j < r.y || j >= r.y + r.h) && x->px[j][i] != y->px[j][i])
                return 0;
    return 1;
}

static int same_in(const Canvas *x, const Canvas *y, UiRect r)
{
    for (int j = r.y; j < r.y + r.h; j++)
        if (memcmp(&x->px[j][r.x], &y->px[j][r.x], (size_t)r.w * 4) != 0)
            return 0;
    return 1;
}

static int premultiplied(const Canvas *c)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int v = c->px[y][x], al = v >> 24;
            if ((v & 0xff) > al || ((v >> 8) & 0xff) > al || ((v >> 16) & 0xff) > al)
                return 0;
        }
    return 1;
}

enum { EFFECTS = 12 };

static int mid(int at, int part)
{
    long long v = (long long)at + part;
    return v > INT_MAX ? INT_MAX : v < INT_MIN ? INT_MIN : (int)v;
}

static void run(int which, Canvas *c, UiRect clip, UiRect r, int t)
{
    static const unsigned int dot[9] = {0, 0xff0000ffu, 0, 0xff0000ffu, 0xff0000ffu, 0xff0000ffu, 0, 0x80000080u, 0};
    UiImage img = {3, 3, dot};
    switch (which) {
    case 0: kit_fx_crossfade(c, clip, r, &from, &to, t); break;
    case 1: kit_fx_wipe(c, clip, r, &from, &to, (KitWipe)(t & 3), t % 40, t); break;
    case 2: kit_fx_iris(c, clip, r, &from, &to, mid(r.x, r.w / 3), mid(r.y, r.h / 2), t); break;
    case 3: kit_fx_mosaic_between(c, clip, r, &from, &to, 16, t); break;
    case 4: kit_fx_mosaic(c, clip, r, 2 + t % 20); break;
    case 5: kit_fx_blur(c, clip, r, 1 + t % 32, 1 + t % 3); break;
    case 6: kit_fx_desaturate(c, clip, r, t); break;
    case 7: kit_fx_tint(c, clip, r, 0x00a06020u, t); break;
    case 8: kit_fx_vignette(c, clip, r, t % 200, 200); break;
    case 9: kit_fx_scanlines(c, clip, r, t); break;
    case 10: kit_fx_shadow(c, clip, r.x, r.y, &img, 2, 2, t % 9, 0xc0000000u); break;
    default: kit_fx_outline(c, clip, r.x, r.y, &img, 0xff00ffffu); break;
    }
}

int main(int argc, char **argv)
{
    picture(&from, 0x20), picture(&to, 0xe0);
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            to.px[y][x] = 0xff000000u | (to.px[y][x] & 0xff) << 16 | (to.px[y][x] & 0xff00) | ((to.px[y][x] >> 16) & 0xff);
    UiRect all = {0, 0, UI_W, UI_H}, r = {330, 200, 250, 130};

    /* transitions: the ends are the pictures themselves, and the middle is between them */
    for (int k = 0; k < 4; k++) {
        a = from;
        run(k, &a, all, all, 0);
        CHECK(memcmp(&a, &from, sizeof a) == 0, "transition %d at 0 is FROM", k);
        run(k, &a, all, all, KIT_FX_ONE);
        CHECK(memcmp(&a, &to, sizeof a) == 0, "transition %d at 256 is TO", k);
        a = from;
        run(k, &a, all, all, 128);
        CHECK(memcmp(&a, &from, sizeof a) != 0 && memcmp(&a, &to, sizeof a) != 0, "transition %d at 128 is neither", k);
        a = from;
        run(k, &a, all, all, -50);
        CHECK(memcmp(&a, &from, sizeof a) == 0, "transition %d below 0 is FROM", k);
        a = from;
        run(k, &a, all, all, 9999);
        CHECK(memcmp(&a, &to, sizeof a) == 0, "transition %d above 256 is TO", k);
        /* in place over FROM and over TO equals out of place */
        b = from;
        run(k, &b, all, r, 100);
        Canvas *self = &keep;
        keep = from;
        switch (k) {
        case 0: kit_fx_crossfade(self, all, r, self, &to, 100); break;
        case 1: kit_fx_wipe(self, all, r, self, &to, (KitWipe)(100 & 3), 100 % 40, 100); break;
        case 2: kit_fx_iris(self, all, r, self, &to, r.x + r.w / 3, r.y + r.h / 2, 100); break;
        default: kit_fx_mosaic_between(self, all, r, self, &to, 16, 100); break;
        }
        CHECK(memcmp(&keep, &b, sizeof b) == 0, "transition %d in place", k);
    }
    /* crossfade is monotonic per channel and exact at the half */
    a = from;
    kit_fx_crossfade(&a, all, all, &from, &to, 128);
    int off = 0;
    for (int y = 0; y < UI_H; y += 7)
        for (int x = 0; x < UI_W; x += 5)
            for (int shift = 0; shift < 32; shift += 8) {
                int f = (int)((from.px[y][x] >> shift) & 0xff), g = (int)((to.px[y][x] >> shift) & 0xff), m = (int)((a.px[y][x] >> shift) & 0xff);
                off += abs(2 * m - (f + g)) > 2 || m < (f < g ? f : g) || m > (f > g ? f : g);
            }
    CHECK(off == 0, "crossfade half is the mean (%d off)", off);
    /* a wipe's hard edge is where it says */
    for (int dir = 0; dir < 4; dir++) {
        a = from;
        kit_fx_wipe(&a, all, r, &from, &to, (KitWipe)dir, 0, 64);
        UiRect done = dir == KIT_WIPE_RIGHT ? (UiRect){r.x, r.y, r.w / 4, r.h} : dir == KIT_WIPE_LEFT ? (UiRect){r.x + r.w - r.w / 4, r.y, r.w / 4, r.h}
                    : dir == KIT_WIPE_DOWN ? (UiRect){r.x, r.y, r.w, r.h / 4} : (UiRect){r.x, r.y + r.h - r.h / 4, r.w, r.h / 4};
        int to_count = 0;
        for (int y = r.y; y < r.y + r.h; y++)
            for (int x = r.x; x < r.x + r.w; x++)
                to_count += a.px[y][x] == to.px[y][x];
        CHECK(same_in(&a, &to, done) && outside_same(&a, &from, r) && abs(to_count - r.w * r.h / 4) <= r.w + r.h,
              "wipe %d: a quarter arrived (%d of %d)", dir, to_count, r.w * r.h);
    }
    /* an iris grows: more of TO at each step, the centre first */
    int last = -1;
    for (int t = 0; t <= KIT_FX_ONE; t += 16) {
        a = from;
        kit_fx_iris(&a, all, all, &from, &to, 400, 250, t);
        int n = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                n += a.px[y][x] == to.px[y][x] && to.px[y][x] != from.px[y][x];
        CHECK(n >= last && (t == 0 || a.px[250][400] == to.px[250][400]), "iris grows at %d (%d after %d)", t, n, last);
        last = n;
    }
    /* mosaic: every block is one colour, its top-left pixel's; size 1 and below change nothing */
    noise(&a);
    keep = a;
    kit_fx_mosaic(&a, all, r, 8);
    int bad = 0;
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++)
            bad += a.px[y][x] != keep.px[r.y + (y - r.y) / 8 * 8][r.x + (x - r.x) / 8 * 8];
    CHECK(bad == 0 && outside_same(&a, &keep, r), "mosaic blocks (%d wrong)", bad);
    b = a;
    kit_fx_mosaic(&a, all, r, 8);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "mosaic twice is mosaic once");
    kit_fx_mosaic(&a, all, r, 1), kit_fx_mosaic(&a, all, r, 0), kit_fx_mosaic(&a, all, r, -5);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "mosaic of size 1 or less does nothing");
    /* blur: a flat picture stays flat; noise gets smoother; the mean holds; stays premultiplied */
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            a.px[y][x] = 0xc0406080u;
    kit_fx_blur(&a, all, all, 9, 3);
    bad = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            bad += a.px[y][x] != 0xc0406080u;
    CHECK(bad == 0, "blur keeps a flat picture (%d changed)", bad);
    noise(&a);
    keep = a;
    kit_fx_blur(&a, all, r, 4, 2);
    long long rough_before = 0, rough_after = 0, sum_before = 0, sum_after = 0;
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w - 1; x++) {
            rough_before += abs((int)(keep.px[y][x] >> 24) - (int)(keep.px[y][x + 1] >> 24));
            rough_after += abs((int)(a.px[y][x] >> 24) - (int)(a.px[y][x + 1] >> 24));
            sum_before += keep.px[y][x] >> 24, sum_after += a.px[y][x] >> 24;
        }
    CHECK(rough_after * 4 < rough_before && outside_same(&a, &keep, r) && premultiplied(&a), "blur smooths (%lld to %lld)", rough_before, rough_after);
    CHECK(llabs(sum_after - sum_before) * 50 < sum_before, "blur keeps the mean (%lld to %lld)", sum_before, sum_after);
    /* a blur through a clip is the same blur, cut */
    b = keep;
    UiRect window = {r.x + 30, r.y + 20, 60, 40};
    kit_fx_blur(&b, window, r, 4, 2);
    CHECK(same_in(&a, &b, window) && outside_same(&b, &keep, window), "a clipped blur is the same blur");
    /* desaturate: full makes grey, none changes nothing, alpha kept */
    noise(&a);
    keep = a;
    kit_fx_desaturate(&a, all, all, 0);
    CHECK(memcmp(&a, &keep, sizeof a) == 0, "desaturate 0");
    kit_fx_desaturate(&a, all, all, KIT_FX_ONE);
    bad = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int v = a.px[y][x];
            bad += (v & 0xff) != ((v >> 8) & 0xff) || (v & 0xff) != ((v >> 16) & 0xff) || (v >> 24) != (keep.px[y][x] >> 24);
        }
    CHECK(bad == 0 && premultiplied(&a), "desaturate 256 is grey with the same alpha (%d wrong)", bad);
    /* tint: full is the colour at each pixel's coverage */
    a = keep;
    kit_fx_tint(&a, all, all, 0x00102030u, KIT_FX_ONE);
    bad = 0;
    for (int y = 0; y < UI_H; y += 3)
        for (int x = 0; x < UI_W; x += 3) {
            unsigned int v = a.px[y][x], al = keep.px[y][x] >> 24;
            bad += (v >> 24) != al || (v & 0xff) != (0x30 * al + 127) / 255 || ((v >> 8) & 0xff) != (0x20 * al + 127) / 255 ||
                   ((v >> 16) & 0xff) != (0x10 * al + 127) / 255;
        }
    CHECK(bad == 0 && premultiplied(&a), "tint 256 (%d wrong)", bad);
    /* vignette: the centre untouched, corners darkest, never brighter */
    picture(&a, 0x80);
    keep = a;
    kit_fx_vignette(&a, all, all, 128, 200);
    bad = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            for (int shift = 0; shift < 24; shift += 8)
                bad += ((a.px[y][x] >> shift) & 0xff) > ((keep.px[y][x] >> shift) & 0xff);
    CHECK(bad == 0 && a.px[180][320] == keep.px[180][320] && (a.px[2][2] & 0xff) < (keep.px[2][2] & 0xff) * 2 / 5 + 2 &&
              (a.px[180][2] & 0xff) > (a.px[2][2] & 0xff), "vignette shape");
    /* scanlines: every other row of R */
    a = keep;
    kit_fx_scanlines(&a, all, r, 128);
    CHECK(same_in(&a, &keep, (UiRect){r.x, r.y, r.w, 1}) && !same_in(&a, &keep, (UiRect){r.x, r.y + 1, r.w, 1}) &&
              same_in(&a, &keep, (UiRect){r.x, r.y + 2, r.w, 1}) && outside_same(&a, &keep, r), "scanlines");
    /* shadow and outline: where they fall, and never on the far side of the clip */
    static unsigned int block_px[20 * 12];
    for (int i = 0; i < 20 * 12; i++)
        block_px[i] = 0xff2040c0u;
    UiImage block = {20, 12, block_px};
    canvas_clear(&a, 0);
    kit_fx_shadow(&a, all, 500, 300, &block, 3, 4, 0, 0x80000000u);
    int n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            n += a.px[y][x] != 0;
    CHECK(n == 20 * 12 && a.px[304][503] == 0x80000000u && a.px[303][503] == 0 && a.px[315][522] == 0x80000000u, "hard shadow is the shape moved (%d)", n);
    canvas_clear(&a, 0);
    kit_fx_shadow(&a, all, 500, 300, &block, 0, 0, 4, 0xff000000u);
    CHECK((a.px[306][510] >> 24) > 200 && (a.px[298][510] >> 24) > 0 && (a.px[298][510] >> 24) < 128 && a.px[294][510] == 0 && premultiplied(&a),
          "soft shadow fades past the shape");
    canvas_clear(&a, 0);
    kit_fx_outline(&a, all, 500, 300, &block, 0xffffffffu);
    n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            n += a.px[y][x] != 0;
    CHECK(n == 22 * 14 && a.px[299][499] == 0xffffffffu && a.px[312][520] == 0xffffffffu && a.px[298][499] == 0, "outline is the shape grown by one (%d)", n);

    /* every effect: nothing outside the clip or the rect, premultiplied in, premultiplied out, any geometry is safe */
    static const UiRect rects[] = {{330, 200, 250, 130}, {-40, -30, 200, 100}, {600, 340, 400, 300}, {0, 0, UI_W, UI_H}, {100, 100, 1, 1},
                                   {50, 50, 0, 10}, {50, 50, 10, -3}, {INT_MAX - 5, INT_MAX - 5, 100, 100}, {INT_MIN, INT_MIN, INT_MAX, INT_MAX},
                                   {-5, 100, INT_MAX, 20}, {700, 400, 50, 50}, {INT_MIN, 0, 10, 10}};
    static const UiRect clips[] = {{0, 0, UI_W, UI_H}, {350, 220, 60, 50}, {-100, -100, 300, 300}, {0, 0, 0, 0}, {INT_MIN, INT_MIN, INT_MAX, INT_MAX},
                                   {630, 350, INT_MAX, INT_MAX}};
    noise(&keep);
    for (int which = 0; which < EFFECTS; which++)
        for (int ri = 0; ri < 12; ri++)
            for (int ci = 0; ci < 6; ci++) {
                a = keep;
                int t = (int)(rnd() % 300) - 20;
                run(which, &a, clips[ci], rects[ri], t);
                /* the area that may change: the clip and the rect, the rect grown for the two that draw around an image */
                UiRect may = rects[ri];
                if (which >= 10)
                    may = (UiRect){mid(may.x, -12), mid(may.y, -12), 3 + 26, 3 + 26};
                long long x0 = may.x > clips[ci].x ? may.x : clips[ci].x, y0 = may.y > clips[ci].y ? may.y : clips[ci].y;
                long long x1 = (long long)may.x + may.w < (long long)clips[ci].x + clips[ci].w ? (long long)may.x + may.w : (long long)clips[ci].x + clips[ci].w;
                long long y1 = (long long)may.y + may.h < (long long)clips[ci].y + clips[ci].h ? (long long)may.y + may.h : (long long)clips[ci].y + clips[ci].h;
                x0 = x0 < 0 ? 0 : x0, y0 = y0 < 0 ? 0 : y0, x1 = x1 > UI_W ? UI_W : x1, y1 = y1 > UI_H ? UI_H : y1;
                UiRect in = x1 > x0 && y1 > y0 && may.w > 0 && may.h > 0 ? (UiRect){(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)} : (UiRect){0, 0, 0, 0};
                CHECK(outside_same(&a, &keep, in), "effect %d rect %d clip %d: nothing outside", which, ri, ci);
                if (which >= 4)
                    CHECK(premultiplied(&a), "effect %d rect %d clip %d: stays premultiplied", which, ri, ci);
            }
    /* null arguments */
    UiImage none = {0, 0, NULL}, huge = {100000, 100000, block_px};
    kit_fx_crossfade(NULL, all, all, &from, &to, 5), kit_fx_crossfade(&a, all, all, NULL, &to, 5), kit_fx_wipe(&a, all, all, &from, NULL, 0, 4, 5);
    kit_fx_iris(NULL, all, all, &from, &to, 0, 0, 5), kit_fx_mosaic(NULL, all, all, 4), kit_fx_blur(NULL, all, all, 4, 1);
    kit_fx_desaturate(NULL, all, all, 5), kit_fx_tint(NULL, all, all, 0, 5), kit_fx_vignette(NULL, all, all, 0, 5), kit_fx_scanlines(NULL, all, all, 5);
    kit_fx_shadow(&a, all, 0, 0, NULL, 0, 0, 0, 0), kit_fx_shadow(&a, all, 0, 0, &none, 0, 0, 0, 0), kit_fx_shadow(&a, all, 0, 0, &huge, 0, 0, 0, 0);
    kit_fx_outline(&a, all, 0, 0, NULL, 0), kit_fx_outline(NULL, all, 0, 0, &block, 0), kit_fx_mosaic_between(&a, all, all, NULL, NULL, 4, 9);
    kit_fx_iris(&a, all, all, &from, &to, INT_MAX, INT_MIN, 77), kit_fx_shadow(&a, all, INT_MAX, INT_MIN, &block, INT_MAX, INT_MIN, 99, 0xff000000u);
    kit_fx_outline(&a, all, INT_MIN, INT_MAX, &block, 0xffffffffu);
    CHECK(1, "null and extreme arguments survive");

    /* shake and flash */
    int dx = 9, dy = 9, moved = 0, biggest = 0;
    for (int t = -3; t < 40; t++) {
        int x1, y1;
        kit_fx_shake(t, 30, 6, &dx, &dy);
        kit_fx_shake(t, 30, 6, &x1, &y1);
        int reach = t < 0 || t >= 30 ? 0 : 6 * (30 - t) / 30 > 1 ? 6 * (30 - t) / 30 : 1;
        CHECK(dx == x1 && dy == y1 && abs(dx) <= reach && abs(dy) <= reach, "shake at %d is (%d, %d) within %d", t, dx, dy, reach);
        moved += dx != 0 || dy != 0;
        biggest = abs(dx) > biggest ? abs(dx) : biggest;
    }
    kit_fx_shake(5, 30, 6, NULL, NULL), kit_fx_shake(5, 0, 6, &dx, &dy);
    CHECK(moved > 15 && biggest >= 3 && dx == 0 && dy == 0, "shake moves, then rests (%d moved, biggest %d)", moved, biggest);
    CHECK(kit_fx_flash(0, 10, 16) == 16 && kit_fx_flash(5, 10, 16) == 8 && kit_fx_flash(10, 10, 16) == 0 && kit_fx_flash(-1, 10, 16) == 0 &&
              kit_fx_flash(0, 10, 99) == 16 && kit_fx_flash(0, 10, -99) == -16 && kit_fx_flash(3, 0, 5) == 0, "flash");

    if (argc > 1) {
        /* a sheet: eight effects over the same picture */
        static Canvas sheet;
        picture(&sheet, 0x60);
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                if (((x / 16) ^ (y / 16)) & 1)
                    sheet.px[y][x] = 0xff000000u | ((sheet.px[y][x] & 0xfefefe) >> 1);
        Canvas *other = &to;
        for (int k = 0; k < 8; k++) {
            UiRect cell = {4 + 159 * (k % 4), 4 + 178 * (k / 4), 155, 174};
            switch (k) {
            case 0: kit_fx_blur(&sheet, all, cell, 6, 3); break;
            case 1: kit_fx_mosaic(&sheet, all, cell, 8); break;
            case 2: kit_fx_desaturate(&sheet, all, cell, 256); break;
            case 3: kit_fx_vignette(&sheet, all, cell, 100, 230); break;
            case 4: kit_fx_wipe(&sheet, all, cell, &sheet, other, KIT_WIPE_RIGHT, 40, 128); break;
            case 5: kit_fx_iris(&sheet, all, cell, &sheet, other, cell.x + cell.w / 2, cell.y + cell.h / 2, 150); break;
            case 6: kit_fx_scanlines(&sheet, all, cell, 110); break;
            default:
                kit_fx_shadow(&sheet, cell, cell.x + 60, cell.y + 70, &block, 4, 5, 4, 0xc0000000u);
                kit_image(&sheet, cell, cell.x + 60, cell.y + 70, &block, kit_paint());
                kit_fx_outline(&sheet, cell, cell.x + 100, cell.y + 110, &block, 0xffffffffu);
                kit_image(&sheet, cell, cell.x + 100, cell.y + 110, &block, kit_paint());
                break;
            }
        }
        char path[512];
        snprintf(path, sizeof path, "%s/fx.png", argv[1]);
        CHECK(kit_canvas_write_png(&sheet, all, path) == 0, "write %s", path);
    }
    printf("kit_fx_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
