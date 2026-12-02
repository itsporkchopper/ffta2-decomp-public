/* Visual effects and the dressed sprite (kit_vfx.h, kit_actor.h).
 * kit_vfx_test [ROM]: the light, particle and motion checks need no ROM;
 * the pop-up numbers and the actor do. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "kit_actor.h"
#include "kit_vfx.h"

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

static Canvas a, b;

static int premultiplied(const Canvas *c)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int p = c->px[y][x], al = p >> 24;
            if ((p & 0xff) > al || (p >> 8 & 0xff) > al || (p >> 16 & 0xff) > al)
                return 0;
        }
    return 1;
}

/* Count of pixels differing from VALUE outside R. */
static int outside(const Canvas *c, UiRect r, unsigned int value)
{
    int n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if ((x < r.x || y < r.y || x >= r.x + r.w || y >= r.y + r.h) && c->px[y][x] != value)
                n++;
    return n;
}

static int lit(const Canvas *c, unsigned int value)
{
    return outside(c, (UiRect){0, 0, 0, 0}, value);
}

int main(int argc, char **argv)
{
    const unsigned int base = UI_RGBA(20, 30, 40, 255);
    static const int extremes[] = {INT_MIN, INT_MIN + 1, -100000, -1, 0, 1, 7, 359, 640, 100000, INT_MAX - 1, INT_MAX};
    enum { NE = sizeof extremes / sizeof extremes[0] };

    /* the sine: exact at the quarters, odd, periodic, bounded */
    CHECK(kit_vfx_sin(0) == 0 && kit_vfx_sin(256) == 256 && kit_vfx_sin(512) == 0 && kit_vfx_sin(768) == -256, "sine at the quarters");
    CHECK(kit_vfx_cos(0) == 256 && kit_vfx_cos(256) == 0 && kit_vfx_cos(512) == -256, "cosine at the quarters");
    for (int i = -3000; i <= 3000; i += 7) {
        CHECK(kit_vfx_sin(i) >= -256 && kit_vfx_sin(i) <= 256, "sine bounded at %d", i);
        CHECK(kit_vfx_sin(i) == kit_vfx_sin(i + 1024) && kit_vfx_sin(i) == -kit_vfx_sin(-i), "sine periodic and odd at %d", i);
    }
    for (int i = 0; i < 256; i++)
        CHECK(kit_vfx_sin(i + 1) >= kit_vfx_sin(i), "sine rises over the first quarter at %d", i);
    for (int i = 0; i < NE; i++)
        (void)kit_vfx_sin(extremes[i]), (void)kit_vfx_cos(extremes[i]);

    /* glow: brightest at the centre, nothing at or past the radius, only adds, inside the clip */
    canvas_clear(&a, base);
    kit_glow(&a, KIT_ALL, 300, 180, 40, UI_RGBA(200, 100, 50, 255), 256);
    CHECK((a.px[180][300] & 0xff) > (a.px[180][320] & 0xff) && (a.px[180][320] & 0xff) > (a.px[180][338] & 0xff), "a glow falls off");
    CHECK(a.px[180][340] == base && a.px[180][260] == base && a.px[139][300] == base, "a glow ends at its radius");
    CHECK(outside(&a, (UiRect){260, 140, 81, 81}, base) == 0 && premultiplied(&a), "a glow stays in its box");
    int darker = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            darker += (a.px[y][x] & 0xff) < 20 || (a.px[y][x] >> 8 & 0xff) < 30;
    CHECK(darker == 0, "light only adds");
    canvas_clear(&a, base);
    kit_glow(&a, (UiRect){300, 180, 10, 10}, 300, 180, 40, 0xffffffffu, 256);
    CHECK(outside(&a, (UiRect){300, 180, 10, 10}, base) == 0 && a.px[185][305] != base, "a glow is clipped");
    canvas_clear(&a, base);
    kit_glow(&a, KIT_ALL, 300, 180, 40, 0xffffffffu, 0);
    kit_ring(&a, KIT_ALL, 300, 180, 40, 4, 0xffffffffu, 0);
    kit_rays(&a, KIT_ALL, 300, 180, 40, 8, 0, 0, 0xffffffffu, 0);
    CHECK(lit(&a, base) == 0, "strength 0 draws nothing");

    /* ring: on the circle, not at the centre or far outside */
    canvas_clear(&a, base);
    kit_ring(&a, KIT_ALL, 300, 180, 50, 6, 0xffffffffu, 256);
    CHECK(a.px[180][350] != base && a.px[130][300] != base && a.px[180][300] == base && a.px[180][360] == base, "a ring is a ring");
    /* shockwave: grows, fades, and is gone outside its life */
    int last = -1, grew = 1;
    for (int t = 0; t < 30; t++) {
        canvas_clear(&a, 0);
        CHECK(kit_shockwave(&a, KIT_ALL, 300, 180, t, 30, 100, 0xffffffffu) == 1, "a shockwave shows at %d", t);
        int far = 0;
        for (int x = 300; x < UI_W; x++)
            if (a.px[180][x])
                far = x - 300;
        grew = grew && far >= last - 2;
        last = far;
        CHECK(far <= 100 + 20, "a shockwave stays within its reach at %d (%d)", t, far);
    }
    CHECK(grew && last > 80, "a shockwave grows to its radius (%d)", last);
    canvas_clear(&a, 0);
    CHECK(kit_shockwave(&a, KIT_ALL, 300, 180, -1, 30, 100, 0xffffffffu) == 0 && kit_shockwave(&a, KIT_ALL, 300, 180, 30, 30, 100, 0xffffffffu) == 0 &&
          kit_shockwave(&a, KIT_ALL, 300, 180, 3, 0, 100, 0xffffffffu) == 0 && lit(&a, 0) == 0, "a shockwave outside its life draws nothing");
    /* rays: the count of bright spokes round a circle, and they turn */
    for (int count = 1; count <= 12; count += 3) {
        canvas_clear(&a, 0);
        kit_rays(&a, KIT_ALL, 300, 180, 100, count, 0, 0, 0xffffffffu, 256);
        int spokes = 0, was = 0, first = -1;
        for (int ang = 0; ang <= 1024; ang += 2) {
            int x = 300 + kit_vfx_cos(ang) * 60 / 256, y = 180 + kit_vfx_sin(ang) * 60 / 256, on = a.px[y][x] != 0;
            if (first < 0)
                first = on;
            if (on && !was && ang > 0)
                spokes++;
            was = on;
        }
        CHECK(spokes == count, "%d rays (%d spokes)", count, spokes);
    }
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_rays(&a, KIT_ALL, 300, 180, 100, 6, 0, 600, 0xffffffffu, 256);
    kit_rays(&b, KIT_ALL, 300, 180, 100, 6, 50, 600, 0xffffffffu, 256);
    CHECK(memcmp(&a, &b, sizeof a) != 0, "rays turn");
    kit_rays(&b, KIT_ALL, 300, 180, 100, 6, 600, 600, 0xffffffffu, 256);
    canvas_clear(&b, 0);
    kit_rays(&b, KIT_ALL, 300, 180, 100, 6, 600, 600, 0xffffffffu, 256);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "and come round in a period");

    /* slash: the edge runs round the sweep, then the tail catches up; nothing outside its life or its reach */
    {
        int lit_at[14], reach_ok = 1;
        for (int t = 0; t < 14; t++) {
            canvas_clear(&a, 0);
            CHECK(kit_slash(&a, KIT_ALL, 300, 180, 40, 0, 512, t, 14, 0xffffffffu) == 1, "a slash shows at %d", t);
            lit_at[t] = lit(&a, 0);
            reach_ok = reach_ok && outside(&a, (UiRect){300 - 52, 180 - 52, 105, 105}, 0) == 0 && premultiplied(&a);
            /* a sweep of half a turn clockwise from +x stays in the lower half */
            for (int y = 0; y < 176; y++)
                for (int x = 0; x < UI_W; x++)
                    reach_ok = reach_ok && a.px[y][x] == 0;
        }
        CHECK(reach_ok, "a slash stays in its sweep and reach");
        CHECK(lit_at[0] == 0 && lit_at[4] > lit_at[1] && lit_at[7] > 100 && lit_at[13] < lit_at[7], "a slash grows then thins (%d %d %d %d)", lit_at[1], lit_at[4], lit_at[7], lit_at[13]);
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        kit_slash(&a, KIT_ALL, 300, 180, 40, 0, 512, 6, 14, 0xffffffffu), kit_slash(&b, KIT_ALL, 300, 180, 40, 0, -512, 6, 14, 0xffffffffu);
        int mirrored = 1;
        for (int y = 1; y < 100; y++)
            for (int x = 240; x < 360; x++)
                mirrored = mirrored && (a.px[180 + y][x] != 0) == (b.px[180 - y][x] != 0);
        CHECK(mirrored, "a negative sweep goes the other way");
        canvas_clear(&a, 0);
        CHECK(kit_slash(&a, KIT_ALL, 300, 180, 40, 0, 512, -1, 14, 0xffffffffu) == 0 && kit_slash(&a, KIT_ALL, 300, 180, 40, 0, 512, 14, 14, 0xffffffffu) == 0 &&
              kit_slash(&a, KIT_ALL, 300, 180, 40, 0, 0, 3, 14, 0xffffffffu) == 0 && kit_slash(&a, KIT_ALL, 300, 180, 40, 0, 512, 3, 0, 0xffffffffu) == 0 &&
              lit(&a, 0) == 0, "no slash outside its life");
        kit_slash(NULL, KIT_ALL, 300, 180, 40, 0, 512, 3, 14, 0xffffffffu);
    }
    /* bolt: joins its ends, the seed changes its shape, clipped */
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_bolt(&a, KIT_ALL, 100, 60, 400, 300, 1, UI_RGBA(160, 200, 255, 255), 256);
    kit_bolt(&b, KIT_ALL, 100, 60, 400, 300, 2, UI_RGBA(160, 200, 255, 255), 256);
    CHECK(a.px[60][100] != 0 && a.px[300][400] != 0 && b.px[60][100] != 0 && memcmp(&a, &b, sizeof a) != 0 && premultiplied(&a), "a bolt joins its ends; seeds differ");
    {
        int rows = 0;
        for (int y = 60; y <= 300; y++) {
            int any = 0;
            for (int x = 0; x < UI_W; x++)
                any = any || a.px[y][x] >> 24 > 200;
            rows += any;
        }
        CHECK(rows >= 235, "a bolt is unbroken (%d rows)", rows);
        canvas_clear(&b, 0);
        kit_bolt(&b, KIT_ALL, 100, 60, 400, 300, 1, UI_RGBA(160, 200, 255, 255), 256);
        CHECK(memcmp(&a, &b, sizeof a) == 0, "the same seed is the same bolt");
        canvas_clear(&b, 0);
        kit_bolt(&b, (UiRect){200, 100, 50, 50}, 100, 60, 400, 300, 1, 0xffffffffu, 256);
        CHECK(outside(&b, (UiRect){200, 100, 50, 50}, 0) == 0, "a bolt is clipped");
        canvas_clear(&b, 0);
        kit_bolt(&b, KIT_ALL, 100, 60, 400, 300, 1, 0xffffffffu, 0), kit_bolt(&b, KIT_ALL, 100, 60, 100, 60, 1, 0xffffffffu, 0);
        CHECK(lit(&b, 0) == 0, "strength 0 is no bolt");
        kit_bolt(&b, KIT_ALL, 100, 60, 100, 60, 1, 0xffffffffu, 256);
        kit_bolt(NULL, KIT_ALL, 1, 1, 9, 9, 1, 0xffffffffu, 256);
    }
    /* bloom: bright things spread light, dark scenes are untouched, only brightens, inside R */
    canvas_clear(&a, base);
    kit_bloom(&a, KIT_ALL, KIT_ALL, 170, 4, 200);
    CHECK(lit(&a, base) == 0, "a dark scene has no bloom");
    kit_fill(&a, KIT_ALL, (UiRect){300, 170, 20, 20}, 0xffffffffu);
    b = a;
    kit_bloom(&a, KIT_ALL, (UiRect){200, 100, 240, 160}, 170, 4, 200);
    {
        int dimmer = 0, changed_out = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++) {
                dimmer += (a.px[y][x] & 0xff) < (b.px[y][x] & 0xff);
                changed_out += a.px[y][x] != b.px[y][x] && (x < 200 || y < 100 || x >= 440 || y >= 260);
            }
        CHECK(a.px[180][297] != base && a.px[180][260] == base && dimmer == 0 && changed_out == 0 && premultiplied(&a), "bloom spreads light near what is bright");
        canvas_clear(&a, 0);
        kit_fill(&a, KIT_ALL, (UiRect){300, 170, 20, 20}, 0xffffffffu);
        kit_bloom(&a, KIT_ALL, KIT_ALL, 100, 8, 256);
        CHECK(premultiplied(&a), "bloom over clear pixels stays premultiplied");
        kit_bloom(NULL, KIT_ALL, KIT_ALL, 100, 8, 256);
    }
    for (int i = 0; i < NE; i++)
        for (int k = 0; k < NE; k++) {
            UiRect cl = {extremes[k], extremes[(k + 2) % NE], extremes[(i + 3) % NE], extremes[(k + 5) % NE]};
            kit_slash(&a, cl, extremes[i], extremes[k], extremes[(i + k) % NE], extremes[(i + 2) % NE], extremes[(k + 3) % NE], extremes[(i + 4) % NE] % 9,
                      9, 0xffffffffu);
            kit_slash(&a, KIT_ALL, 300, 180, 30, extremes[i], extremes[k], extremes[(i + 1) % NE], extremes[(k + 1) % NE], 0xffffffffu);
            kit_bolt(&a, cl, extremes[i], extremes[k], extremes[(i + 1) % NE], extremes[(k + 1) % NE], (unsigned int)extremes[i], 0xffffffffu, extremes[k]);
            kit_bloom(&a, cl, (UiRect){extremes[i], extremes[k], extremes[(i + 1) % NE], extremes[(k + 1) % NE]}, extremes[i], extremes[k], extremes[(i + k) % NE]);
        }
    checks++;

    /* the camera */
    {
        UiRect r = {100, 60, 400, 240};
        canvas_clear(&a, base);
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                a.px[y][x] = UI_RGBA(x & 255, y & 255, (x * 7 + y * 3) & 255, 255);
        b = a;
        kit_zoom(&a, KIT_ALL, r, 300, 180, 256);
        CHECK(memcmp(&a, &b, sizeof a) == 0, "zoom 1 changes nothing");
        kit_zoom(&a, KIT_ALL, r, 300, 180, 512);
        int right = 1;
        for (int y = r.y; y < r.y + r.h; y++)
            for (int x = r.x; x < r.x + r.w; x++)
                right = right && a.px[y][x] == b.px[180 + (y - 180) / 2][300 + (x - 300) / 2];
        CHECK(right && a.px[180][300] == b.px[180][300], "zoom 2 doubles every texel about its centre");
        int out_changed = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                out_changed += (x < r.x || y < r.y || x >= r.x + r.w || y >= r.y + r.h) && a.px[y][x] != b.px[y][x];
        CHECK(out_changed == 0, "zoom stays in its rect");
        a = b;
        kit_zoom(&a, (UiRect){200, 100, 50, 50}, r, 300, 180, 700);
        out_changed = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                out_changed += (x < 200 || y < 100 || x >= 250 || y >= 150) && a.px[y][x] != b.px[y][x];
        CHECK(out_changed == 0, "zoom is clipped");

        canvas_clear(&a, 0);
        kit_fill(&a, KIT_ALL, (UiRect){300, 100, 10, 50}, 0xffffffffu);
        b = a;
        kit_aberration(&a, KIT_ALL, KIT_ALL, 0);
        CHECK(memcmp(&a, &b, sizeof a) == 0, "no aberration changes nothing");
        kit_aberration(&a, KIT_ALL, KIT_ALL, 3);
        /* red comes from the left so it shifts right; blue the other way; green and alpha stay */
        CHECK(a.px[120][300] == UI_RGBA(0, 255, 255, 255) && a.px[120][309] == UI_RGBA(255, 255, 0, 255) && a.px[120][305] == 0xffffffffu,
              "aberration pulls red and blue apart (%08x %08x)", a.px[120][300], a.px[120][309]);
        CHECK(a.px[120][311] == 0 && a.px[120][298] == 0 && premultiplied(&a), "and never lights a clear pixel");
        a = b;
        kit_aberration(&a, (UiRect){0, 0, 640, 110}, (UiRect){0, 105, 640, 100}, 3);
        CHECK(a.px[104][300] == b.px[104][300] && a.px[107][300] != b.px[107][300] && a.px[112][300] == b.px[112][300], "aberration keeps to its rect and clip");

        canvas_clear(&a, base), canvas_clear(&b, base);
        kit_speedlines(&a, KIT_ALL, KIT_ALL, 320, 180, 60, 40, 10, 0xffffffffu, 256);
        int inside = 0, far_lit = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++) {
                int d2 = (x - 320) * (x - 320) + (y - 180) * (y - 180);
                inside += d2 < 59 * 59 && a.px[y][x] != base;
                far_lit += d2 > 150 * 150 && a.px[y][x] != base;
            }
        CHECK(inside == 0 && far_lit > 500 && premultiplied(&a), "speed lines leave the middle clear (%d) and reach out (%d)", inside, far_lit);
        kit_speedlines(&b, KIT_ALL, KIT_ALL, 320, 180, 60, 40, 11, 0xffffffffu, 256);
        CHECK(memcmp(&a, &b, sizeof a) == 0, "speed lines hold for two ticks");
        canvas_clear(&b, base);
        kit_speedlines(&b, KIT_ALL, KIT_ALL, 320, 180, 60, 40, 12, 0xffffffffu, 256);
        CHECK(memcmp(&a, &b, sizeof a) != 0, "then flicker");
        canvas_clear(&b, base);
        kit_speedlines(&b, (UiRect){0, 0, 100, 100}, (UiRect){50, 50, 300, 300}, 320, 180, 60, 40, 10, 0xffffffffu, 256);
        CHECK(outside(&b, (UiRect){50, 50, 50, 50}, base) == 0, "speed lines keep to their rect and clip");
        canvas_clear(&b, base);
        kit_speedlines(&b, KIT_ALL, KIT_ALL, 320, 180, 60, 40, 10, 0xffffffffu, 0);
        CHECK(lit(&b, base) == 0, "strength 0 is no lines");
        for (int i = 0; i < NE; i++)
            for (int k = 0; k < NE; k++) {
                UiRect cl = {extremes[k], extremes[(k + 2) % NE], extremes[(i + 3) % NE], extremes[(k + 5) % NE]};
                UiRect rr = {extremes[i], extremes[(k + 1) % NE], extremes[(i + 2) % NE], extremes[(k + 3) % NE]};
                kit_zoom(&b, cl, rr, extremes[k], extremes[i], extremes[(i + k) % NE]);
                kit_zoom(&b, KIT_ALL, KIT_ALL, extremes[k], extremes[i], 300 + (i * 97 + k * 31) % 1800);
                kit_aberration(&b, cl, rr, extremes[(i + k) % NE]);
                kit_speedlines(&b, cl, rr, extremes[k], extremes[i], extremes[(i + 1) % NE], extremes[(k + 1) % NE], (unsigned int)extremes[i], 0xffffffffu,
                               extremes[(i + k) % NE]);
            }
        kit_zoom(NULL, KIT_ALL, KIT_ALL, 1, 1, 512), kit_aberration(NULL, KIT_ALL, KIT_ALL, 2);
        kit_speedlines(NULL, KIT_ALL, KIT_ALL, 1, 1, 1, 4, 0, 0xffffffffu, 256);
        checks++;
    }

    /* particles: every kind is deterministic, clipped, moves, and changes with the seed */
    UiRect area = {200, 100, 240, 160}, clip = {150, 60, 340, 240};
    for (int kind = 0; kind < KIT_PARTICLE_COUNT; kind++) {
        KitEmitter e = kit_emitter((KitParticleKind)kind, area);
        int duration = kit_emitter_duration(&e), t = duration ? duration / 3 : 40;
        canvas_clear(&a, base), canvas_clear(&b, base);
        int alive = kit_particles(&a, clip, &e, t);
        CHECK(alive > 0 && lit(&a, base) > 0, "kind %d draws (%d alive)", kind, alive);
        CHECK(kit_particles(&b, clip, &e, t) == alive && memcmp(&a, &b, sizeof a) == 0, "kind %d is the same twice", kind);
        CHECK(outside(&a, clip, base) == 0 && premultiplied(&a), "kind %d stays in the clip", kind);
        canvas_clear(&b, base);
        kit_particles(&b, clip, &e, t + 5);
        CHECK(memcmp(&a, &b, sizeof a) != 0, "kind %d moves", kind);
        canvas_clear(&b, base);
        e.seed = 99;
        kit_particles(&b, clip, &e, t);
        CHECK(memcmp(&a, &b, sizeof a) != 0, "kind %d: another seed is another arrangement", kind);
        if (duration) {
            canvas_clear(&b, base);
            CHECK(kit_particles(&b, clip, &e, duration) == 0 && kit_particles(&b, clip, &e, duration + 1000) == 0 && lit(&b, base) == 0,
                  "kind %d is over after %d ticks", kind, duration);
        } else {
            /* a looping kind keeps going for a long time */
            canvas_clear(&b, base);
            CHECK(kit_particles(&b, clip, &e, 1000000) > 0, "kind %d loops", kind);
        }
        canvas_clear(&b, base);
        CHECK(kit_particles(&b, clip, &e, -1) == 0 && lit(&b, base) == 0, "kind %d: nothing before tick 0", kind);
        /* extremes of every field */
        for (int i = 0; i < NE; i++) {
            KitEmitter x = e;
            x.count = extremes[i], x.life = extremes[(i + 3) % NE], x.speed = extremes[(i + 5) % NE], x.size = extremes[(i + 7) % NE];
            x.area = (UiRect){extremes[i], extremes[(i + 1) % NE], extremes[(i + 2) % NE], extremes[(i + 4) % NE]};
            x.seed = (unsigned int)extremes[i];
            canvas_clear(&b, base);
            kit_particles(&b, clip, &x, extremes[(i + 6) % NE]);
            CHECK(outside(&b, clip, base) == 0, "kind %d extreme %d stays in the clip", kind, i);
            x.area = area;
            kit_particles(&b, (UiRect){extremes[i], extremes[(i + 1) % NE], extremes[(i + 2) % NE], extremes[(i + 4) % NE]}, &x, 20);
        }
    }
    {
        KitEmitter bad = kit_emitter((KitParticleKind)99, area);
        CHECK(bad.kind == KIT_PARTICLE_SPARKLE, "an unknown kind is the first");
        bad.kind = (KitParticleKind)99;
        canvas_clear(&a, base);
        CHECK(kit_particles(&a, KIT_ALL, &bad, 5) == 0 && kit_particles(NULL, KIT_ALL, &bad, 5) == 0 && kit_particles(&a, KIT_ALL, NULL, 5) == 0 &&
              kit_emitter_duration(&bad) == 0 && kit_emitter_duration(NULL) == 0 && lit(&a, base) == 0, "bad emitters draw nothing");
        KitEmitter more = kit_emitter(KIT_PARTICLE_SNOW, area), fewer = more;
        more.count = 400, fewer.count = 5;
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        kit_particles(&a, KIT_ALL, &more, 60), kit_particles(&b, KIT_ALL, &fewer, 60);
        CHECK(lit(&a, 0) > lit(&b, 0) * 10, "count is the count");
    }
    /* light with extreme geometry */
    for (int i = 0; i < NE; i++)
        for (int k = 0; k < NE; k++) {
            UiRect cl = {extremes[k], extremes[(k + 2) % NE], extremes[(i + 3) % NE], extremes[(k + 5) % NE]};
            kit_glow(&a, cl, extremes[i], extremes[k], extremes[(i + k) % NE], 0xffffffffu, extremes[(i + 1) % NE]);
            kit_ring(&a, cl, extremes[i], extremes[k], extremes[(i + k) % NE], extremes[(i + 2) % NE], 0xffffffffu, 256);
            kit_shockwave(&a, cl, extremes[i], extremes[k], extremes[(i + 4) % NE], extremes[(k + 1) % NE], extremes[(i + k) % NE], 0xffffffffu);
            kit_rays(&a, cl, extremes[i], extremes[k], extremes[(i + k) % NE], extremes[(i + 2) % NE], (unsigned int)extremes[k],
                     extremes[(i + 6) % NE], 0xffffffffu, 256);
        }
    kit_glow(NULL, KIT_ALL, 0, 0, 10, 0xffffffffu, 256), kit_ring(NULL, KIT_ALL, 0, 0, 10, 2, 0xffffffffu, 256);
    kit_rays(NULL, KIT_ALL, 0, 0, 10, 4, 0, 0, 0xffffffffu, 256);
    checks++;

    /* pop-ups: shown for KIT_POPUP_TICKS, fade at the end, each kind its own path */
    for (int kind = 0; kind < KIT_POPUP_COUNT; kind++) {
        int dx, dy, alpha, top = 0;
        CHECK(kit_popup_at((KitPopupKind)kind, -1, &dx, &dy, &alpha) == 0 && alpha == 0, "kind %d: not before tick 0", kind);
        CHECK(kit_popup_at((KitPopupKind)kind, KIT_POPUP_TICKS, &dx, &dy, &alpha) == 0 && alpha == 0, "kind %d: gone at the end", kind);
        for (int t = 0; t < KIT_POPUP_TICKS; t++) {
            CHECK(kit_popup_at((KitPopupKind)kind, t, &dx, &dy, &alpha) == 1 && alpha > 0 && alpha <= 255, "kind %d shows at %d", kind, t);
            CHECK(dy <= 0 && dy > -60 && dx > -20 && dx < 20, "kind %d stays near its anchor at %d (%d, %d)", kind, t, dx, dy);
            top = dy < top ? dy : top;
        }
        CHECK(top < -8 && alpha < 60, "kind %d rises (%d) and fades (%d)", kind, top, alpha);
        CHECK(kit_popup_at((KitPopupKind)kind, 3, NULL, NULL, NULL) == 1, "kind %d: outputs are optional", kind);
    }
    {
        int cy, dy;
        kit_popup_at(KIT_POPUP_CRITICAL, 9, NULL, &cy, NULL), kit_popup_at(KIT_POPUP_DAMAGE, 9, NULL, &dy, NULL);
        CHECK(cy < dy, "a critical hops higher");
    }

    /* motions */
    {
        int x, y, lift, peak = 0, landed = 0;
        CHECK(kit_actor_hop(10, 20, 110, 70, -5, 50, 25, 12, &x, &y, &lift) == 0 && x == 10 && y == 20 && lift == 0, "a hop starts at its start");
        CHECK(kit_actor_hop(10, 20, 110, 70, 50, 50, 25, 12, &x, &y, &lift) == 0 && x == 110 && y == 70 && lift == 0, "and ends at its end");
        CHECK(kit_actor_hop(10, 20, 110, 70, 5, 0, 25, 12, &x, &y, &lift) == 0 && x == 110 && y == 70, "a hop of no time is at its end");
        for (int t = 0; t < 50; t++) {
            int px = x;
            CHECK(kit_actor_hop(10, 20, 110, 70, t, 50, 25, 12, &x, &y, &lift) == 1 && lift >= 0 && lift <= 12, "hop lift at %d (%d)", t, lift);
            CHECK(t == 0 || x >= px, "a hop moves forward at %d", t);
            peak = lift > peak ? lift : peak;
            landed += lift == 0;
        }
        CHECK(peak >= 11 && landed == 2, "two hops reach the height and land (%d, %d)", peak, landed);
        CHECK(kit_actor_hop(INT_MIN, INT_MIN, INT_MAX, INT_MAX, 7, 9, INT_MAX, INT_MAX, &x, &y, &lift) == 1 && lift >= 0, "hop extremes");
        kit_actor_hop(0, 0, 1, 1, 1, 2, 0, 5, NULL, NULL, NULL);
        int sx, sy, wide = 0, tall = 0;
        for (int t = 0; t < 20; t++) {
            kit_actor_squash(t, 20, 60, &sx, &sy);
            CHECK(sx + sy == 512 && sx > 128 && sy > 128, "squash keeps its area at %d", t);
            wide += sx > 256, tall += sy > 256;
        }
        CHECK(wide > 2 && tall > 2, "a landing is wide then tall (%d, %d)", wide, tall);
        kit_actor_squash(0, 20, 60, &sx, &sy);
        CHECK(sx == 316 && sy == 196, "squash starts at its amount (%d, %d)", sx, sy);
        kit_actor_squash(20, 20, 60, &sx, &sy);
        CHECK(sx == 256 && sy == 256, "and settles");
        kit_actor_squash(-1, 20, INT_MAX, &sx, &sy), kit_actor_squash(3, INT_MAX, INT_MAX, NULL, NULL);
        int flash, dx;
        CHECK(kit_actor_hit(0, 12, 6, &flash, &dx) == 1 && flash == 256 && dx == 6, "a hit starts full");
        CHECK(kit_actor_hit(12, 12, 6, &flash, &dx) == 0 && flash == 0 && dx == 0 && kit_actor_hit(-1, 12, 6, &flash, &dx) == 0, "and ends");
        int prev = 257;
        for (int t = 0; t < 12; t++) {
            kit_actor_hit(t, 12, 6, &flash, &dx);
            CHECK(flash < prev && dx >= -6 && dx <= 6, "a hit's flash falls at %d", t);
            prev = flash;
        }
        kit_actor_hit(3, INT_MAX, INT_MAX, NULL, NULL);
        for (unsigned int t = 0; t < 200; t += 3)
            CHECK(kit_actor_bob(t, 40, 6) >= 0 && kit_actor_bob(t, 40, 6) <= 6 && kit_actor_bob(t, 40, 6) == kit_actor_bob(t + 40, 40, 6), "bob at %u", t);
        CHECK(kit_actor_bob(5, 0, 6) == 0 && kit_actor_bob(UINT_MAX, INT_MAX, INT_MAX) >= 0, "bob extremes");
    }

    if (argc < 2 || kit_open(argv[1]) != 0) {
        printf("kit_vfx_test (no ROM): %d checks, %d failures\n", checks, failures);
        return failures != 0;
    }

    /* pop-up numbers and words */
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_popup_number(&a, KIT_ALL, 300, 200, 128, KIT_POPUP_DAMAGE, 30) == 1 && lit(&a, 0) > 50 && premultiplied(&a), "a number shows");
    CHECK(kit_popup_number(&b, KIT_ALL, 300, 200, -128, KIT_POPUP_DAMAGE, 30) == 1 && memcmp(&a, &b, sizeof a) == 0, "a negative value shows as its size");
    canvas_clear(&b, 0);
    kit_popup_number(&b, KIT_ALL, 300, 200, 128, KIT_POPUP_HEAL, 30);
    CHECK(memcmp(&a, &b, sizeof a) != 0, "a heal looks different");
    canvas_clear(&b, 0);
    CHECK(kit_popup_number(&b, KIT_ALL, 300, 200, 128, KIT_POPUP_DAMAGE, KIT_POPUP_TICKS) == 0 && kit_popup_number(&b, KIT_ALL, 300, 200, 128, KIT_POPUP_DAMAGE, -1) == 0 &&
          kit_popup_text(&b, KIT_ALL, 300, 200, "Miss", 17, KIT_POPUP_MISS, 99) == 0 && lit(&b, 0) == 0, "nothing outside a pop-up's life");
    CHECK(kit_popup_text(&b, KIT_ALL, 300, 200, "Miss", 17, KIT_POPUP_MISS, 10) == 1 && lit(&b, 0) > 20, "a word shows");
    canvas_clear(&b, 0);
    kit_popup_number(&b, (UiRect){300, 150, 4, 60}, 300, 200, 128, KIT_POPUP_DAMAGE, 30);
    CHECK(outside(&b, (UiRect){300, 150, 4, 60}, 0) == 0, "a number is clipped");
    for (int i = 0; i < NE; i++) {
        kit_popup_number(&b, KIT_ALL, extremes[i], extremes[(i + 1) % NE], extremes[(i + 2) % NE], (KitPopupKind)(i % 5), extremes[(i + 3) % NE] % 60);
        kit_popup_text(&b, KIT_ALL, extremes[i], extremes[(i + 1) % NE], i % 2 ? "Guard" : NULL, extremes[(i + 2) % NE], (KitPopupKind)(i % 5), i);
    }
    kit_popup_number(&b, KIT_ALL, 300, 200, LONG_MIN, KIT_POPUP_DAMAGE, 5), kit_popup_number(NULL, KIT_ALL, 300, 200, 5, KIT_POPUP_DAMAGE, 5);
    checks++;

    /* the actor: plain = the sprite over its shadow */
    int set = 8, anim = 1;
    KitActor plain = kit_actor(set, anim, 0, 0);
    plain.shadow = 0;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_actor_draw(&a, KIT_ALL, 300, 200, &plain, 10) == 1, "an actor draws");
    kit_sprite_draw(&b, KIT_ALL, 300, 200, set, anim, 10, 0, 0, kit_paint());
    CHECK(memcmp(&a, &b, sizeof a) == 0 && lit(&a, 0) > 100, "a plain actor is kit_sprite_draw's picture");
    int body = lit(&a, 0);
    {
        /* every sprite the ROM has fits the actor's box: each animation, facing and a spread of ticks */
        int boxes = 0, cut = 0;
        for (int st = 0; st < kit_sprite_set_count(); st++)
            for (int an = 0; an < kit_sprite_animation_count(st); an++)
                for (int dir = 0; dir < 4; dir++)
                    for (unsigned int t = 0; t < 64; t += 7) {
                        UiRect box;
                        if (kit_sprite_bounds(st, an, t, KIT_SPRITE_DIRECTION(dir), &box) != 0 || box.w <= 0)
                            continue;
                        boxes++;
                        cut += -box.x > KIT_ACTOR_FOOT_X - 1 || box.x + box.w > KIT_ACTOR_CELL_W - KIT_ACTOR_FOOT_X - 1 || -box.y > KIT_ACTOR_FOOT_Y - 1 ||
                               box.y + box.h > KIT_ACTOR_CELL_H - KIT_ACTOR_FOOT_Y - 1;
                    }
        CHECK(boxes > 100000 && cut == 0, "all %d sprite boxes fit the actor's box (%d cut)", boxes, cut);
        /* and a plain actor is the sprite for a spread of sets, facings and ticks */
        static Canvas one, two;
        int compared = 0;
        for (int st = 0; st < kit_sprite_set_count(); st += 13)
            for (int dir = 0; dir < 4; dir++) {
                int an = (st + dir) % (kit_sprite_animation_count(st) > 0 ? kit_sprite_animation_count(st) : 1);
                unsigned int t = (unsigned int)(st * 3 + dir * 5);
                KitActor p = kit_actor(st, an, dir & 1, KIT_SPRITE_DIRECTION(dir));
                p.shadow = 0;
                canvas_clear(&one, 0), canvas_clear(&two, 0);
                kit_actor_draw(&one, KIT_ALL, 320, 220, &p, t);
                kit_sprite_draw(&two, KIT_ALL, 320, 220, st, an, t, dir & 1, KIT_SPRITE_DIRECTION(dir), kit_paint());
                CHECK(memcmp(&one, &two, sizeof one) == 0, "plain actor = sprite for set %d anim %d facing %d", st, an, dir);
                compared++;
            }
        CHECK(compared == 100, "%d sets and facings compared", compared);
    }
    {
        KitActor x = plain;
        x.shadow = 120;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        int with = lit(&b, 0), same = 1;
        for (int y = 0; y < UI_H; y++)
            for (int xx = 0; xx < UI_W; xx++)
                same = same && (!(a.px[y][xx] >> 24 == 255) || a.px[y][xx] == b.px[y][xx]);
        CHECK(with > body && same && premultiplied(&b), "a shadow lies under the sprite (%d > %d)", with, body);
        /* lifted: the sprite moves up, the shadow shrinks */
        Canvas *up = malloc(sizeof *up);
        x.lift = 30;
        canvas_clear(up, 0);
        kit_actor_draw(up, KIT_ALL, 300, 200, &x, 10);
        int low = 0, low_up = 0;
        for (int y = 200; y < 215; y++)
            for (int xx = 280; xx < 320; xx++)
                low += b.px[y][xx] >> 24 != 0, low_up += up->px[y][xx] >> 24 != 0;
        CHECK(low_up < low && low_up > 0, "a lifted actor's shadow shrinks (%d < %d)", low_up, low);
        free(up);

        x = plain, x.outline = UI_RGBA(0, 0, 0, 255);
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        int black = 0, kept = 1;
        for (int y = 0; y < UI_H; y++)
            for (int xx = 0; xx < UI_W; xx++) {
                black += b.px[y][xx] == 0xff000000u && a.px[y][xx] == 0;
                kept = kept && (a.px[y][xx] == 0 || a.px[y][xx] == b.px[y][xx]);
            }
        CHECK(black > 30 && kept, "an outline surrounds the sprite and leaves it alone (%d)", black);

        x = plain, x.flash = 256, x.flash_color = UI_RGBA(255, 0, 0, 255);
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        int red = 1, shape = 1;
        for (int y = 0; y < UI_H; y++)
            for (int xx = 0; xx < UI_W; xx++) {
                shape = shape && (a.px[y][xx] >> 24) == (b.px[y][xx] >> 24);
                if (b.px[y][xx] >> 24 == 255)
                    red = red && b.px[y][xx] == UI_RGBA(255, 0, 0, 255);
            }
        CHECK(red && shape && premultiplied(&b), "a full flash is the colour in the sprite's shape");
        x.flash = 0;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        CHECK(memcmp(&a, &b, sizeof a) == 0, "no flash is the sprite");

        x = plain, x.scale_x = x.scale_y = 512;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        CHECK(lit(&b, 0) == body * 4, "twice the size is four times the pixels (%d, %d)", lit(&b, 0), body);
        x.scale_x = 256, x.scale_y = 128;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        CHECK(lit(&b, 0) < body && lit(&b, 0) > body / 4, "squashed");

        x = plain, x.trail = 3, x.trail_dx = 12;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        int front = 1;
        for (int y = 0; y < UI_H; y++)
            for (int xx = 0; xx < UI_W; xx++)
                front = front && (a.px[y][xx] >> 24 != 255 || a.px[y][xx] == b.px[y][xx]);
        CHECK(lit(&b, 0) > body * 2 && front && premultiplied(&b), "afterimages trail behind and the sprite is on top");

        x = plain, x.gray = 256;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        int grey = 1, coloured = 0;
        for (int y = 0; y < UI_H; y++)
            for (int xx = 0; xx < UI_W; xx++) {
                unsigned int p = b.px[y][xx], q = a.px[y][xx];
                grey = grey && (p & 0xff) == (p >> 8 & 0xff) && (p & 0xff) == (p >> 16 & 0xff) && p >> 24 == q >> 24;
                coloured += (q & 0xff) != (q >> 8 & 0xff);
            }
        CHECK(grey && coloured > 50, "fully grey has no colour and the same shape");
        int left = body;
        for (int amount = 0; amount <= 256; amount += 16) {
            x = plain, x.dissolve = amount;
            canvas_clear(&b, 0);
            int drew = kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10), now = lit(&b, 0), kept_px = 1;
            for (int y = 0; y < UI_H; y++)
                for (int xx = 0; xx < UI_W; xx++)
                    kept_px = kept_px && (b.px[y][xx] == 0 || b.px[y][xx] == a.px[y][xx]);
            CHECK(now <= left && kept_px && drew == 1, "dissolve %d only removes texels (%d <= %d)", amount, now, left);
            left = now;
        }
        CHECK(left == 0, "fully dissolved is gone (%d)", left);
        x = plain, x.dissolve = 128;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        CHECK(lit(&b, 0) > body / 3 && lit(&b, 0) < body * 2 / 3, "half dissolved is about half (%d of %d)", lit(&b, 0), body);

        x = plain, x.alpha = 128;
        canvas_clear(&b, 0);
        kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10);
        CHECK(lit(&b, 0) == body && memcmp(&a, &b, sizeof a) != 0 && premultiplied(&b), "half alpha");
        x.hidden = 1;
        canvas_clear(&b, 0);
        CHECK(kit_actor_draw(&b, KIT_ALL, 300, 200, &x, 10) == 0 && lit(&b, 0) == 0, "hidden draws nothing");

        x = plain, x.shadow = 200, x.outline = 0xff000000u, x.trail = 6, x.trail_dx = 20, x.scale_x = x.scale_y = 768;
        UiRect cl = {290, 150, 30, 40};
        canvas_clear(&b, 0);
        kit_actor_draw(&b, cl, 300, 200, &x, 10);
        CHECK(outside(&b, cl, 0) == 0 && lit(&b, 0) > 0, "a dressed actor is clipped");
        for (int i = 0; i < NE; i++) {
            KitActor e = plain;
            e.scale_x = extremes[i], e.scale_y = extremes[(i + 1) % NE], e.lift = extremes[(i + 2) % NE], e.shadow = extremes[(i + 3) % NE];
            e.flash = extremes[(i + 4) % NE], e.alpha = extremes[(i + 5) % NE], e.trail = extremes[(i + 6) % NE];
            e.trail_dx = extremes[(i + 7) % NE], e.trail_dy = extremes[(i + 8) % NE], e.trail_ticks = extremes[(i + 9) % NE];
            e.outline = (unsigned int)extremes[i], e.tint = (unsigned int)extremes[(i + 1) % NE];
            e.gray = extremes[(i + 10) % NE], e.dissolve = extremes[(i + 11) % NE];
            canvas_clear(&b, 0);
            kit_actor_draw(&b, cl, 300, 200, &e, (unsigned int)extremes[(i + 2) % NE]);
            CHECK(outside(&b, cl, 0) == 0, "actor extreme %d stays in the clip", i);
            kit_actor_draw(&b, KIT_ALL, extremes[i], extremes[(i + 1) % NE], &plain, 3);
            e = plain, e.set = extremes[i], e.anim = extremes[(i + 1) % NE], e.palette = extremes[(i + 2) % NE], e.flags = extremes[(i + 3) % NE];
            kit_actor_draw(&b, KIT_ALL, 300, 200, &e, 3);
        }
        CHECK(kit_actor_draw(NULL, KIT_ALL, 0, 0, &plain, 0) == 0 && kit_actor_draw(&b, KIT_ALL, 0, 0, NULL, 0) == 0, "bad arguments");
    }

    /* a sheet for the eye */
    if (argc > 2) {
        static Canvas sheet;
        canvas_clear(&sheet, UI_RGBA(18, 20, 34, 255));
        for (int kind = 0; kind < KIT_PARTICLE_COUNT; kind++) {
            UiRect cell = {8 + kind % 5 * 126, 8 + kind / 5 * 110, 118, 100};
            kit_fill(&sheet, KIT_ALL, cell, UI_RGBA(30, 34, 54, 255));
            KitEmitter e = kit_emitter((KitParticleKind)kind, cell);
            kit_particles(&sheet, cell, &e, kit_emitter_duration(&e) ? kit_emitter_duration(&e) / 3 : 50);
        }
        kit_glow(&sheet, KIT_ALL, 560, 170, 50, UI_RGBA(120, 255, 160, 255), 200);
        kit_rays(&sheet, KIT_ALL, 60, 290, 60, 10, 30, 600, UI_RGBA(255, 233, 168, 255), 120);
        kit_shockwave(&sheet, KIT_ALL, 180, 290, 10, 26, 60, UI_RGBA(255, 240, 192, 255));
        kit_slash(&sheet, KIT_ALL, 590, 60, 30, 600, 500, 8, 14, UI_RGBA(255, 250, 220, 255));
        kit_bolt(&sheet, KIT_ALL, 520, 120, 620, 230, 3, UI_RGBA(150, 190, 255, 255), 256);
        for (int i = 0; i < 5; i++) {
            KitActor x = kit_actor(set, anim, i & 1, 0);
            x.scale_x = x.scale_y = 512;
            x.outline = i == 1 ? 0xff000000u : 0;
            x.flash = i == 2 ? 200 : 0;
            x.lift = i == 3 ? 24 : 0;
            x.trail = i == 4 ? 4 : 0, x.trail_dx = 9, x.trail_ticks = 2;
            x.gray = i == 0 ? 256 : 0, x.dissolve = i == 0 ? 96 : 0;
            kit_actor_draw(&sheet, KIT_ALL, 270 + i * 70, 320, &x, 12);
        }
        for (int kind = 0; kind < KIT_POPUP_COUNT; kind++)
            kit_popup_number(&sheet, KIT_ALL, 480 + kind * 40, 250, 128 + kind * 111, (KitPopupKind)kind, 12);
        char path[1024];
        snprintf(path, sizeof path, "%s/vfx.png", argv[2]);
        CHECK(kit_canvas_write_png(&sheet, KIT_ALL, path) == 0, "write %s", path);
    }
    printf("kit_vfx_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
