/* Visual effects: see kit_vfx.h. Whole-number arithmetic throughout. */
#include "kit_vfx.h"

#include <string.h>

#include "kit_fx.h"
#include "kit_text.h"
#include "kit_widgets.h"

static UiRect bounds(UiRect clip, long long x0, long long y0, long long x1, long long y1)
{
    long long cx1 = (long long)clip.x + clip.w, cy1 = (long long)clip.y + clip.h;
    if (clip.w <= 0 || clip.h <= 0)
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

/* COLOR scaled by K of 256. */
static unsigned int scaled(unsigned int color, int k)
{
    unsigned int out = 0;
    if (k >= 256)
        return color;
    if (k <= 0)
        return 0;
    for (int shift = 0; shift < 32; shift += 8)
        out |= ((((color >> shift) & 0xff) * (unsigned int)k + 128) >> 8) << shift;
    return out;
}

static unsigned int add(unsigned int dst, unsigned int src)
{
    unsigned int out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        unsigned int v = ((dst >> shift) & 0xff) + ((src >> shift) & 0xff);
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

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

static unsigned int between(unsigned int a, unsigned int b, int t)
{
    unsigned int out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        int x = (int)((a >> shift) & 0xff), y = (int)((b >> shift) & 0xff);
        out |= (unsigned int)(x + (y - x) * t / 256) << shift;
    }
    return out;
}

/* Bhaskara's approximation, exact at 0, a quarter and a half turn and
 * within 0.2 percent between. */
int kit_vfx_sin(int angle)
{
    int a = angle % 1024;
    if (a < 0)
        a += 1024;
    int negative = a >= 512;
    if (negative)
        a -= 512;
    long long q = (long long)a * (512 - a);
    int v = (int)(256 * 16 * q / (5 * 262144 - 4 * q));
    return negative ? -v : v;
}

int kit_vfx_cos(int angle)
{
    return kit_vfx_sin(angle % 1024 + 256);
}

static unsigned int hash(unsigned int v)
{
    v ^= v >> 16;
    v *= 0x7feb352du;
    v ^= v >> 15;
    v *= 0x846ca68bu;
    v ^= v >> 16;
    return v;
}

static int isqrt(long long v)
{
    long long r = 0, bit = 1LL << 40;
    while (bit > v)
        bit >>= 2;
    while (bit) {
        if (v >= r + bit) {
            v -= r + bit;
            r = (r >> 1) + bit;
        } else
            r >>= 1;
        bit >>= 2;
    }
    return (int)r;
}

void kit_glow(Canvas *c, UiRect clip, int cx, int cy, int radius, unsigned int color, int strength)
{
    radius = clamp(radius, 1, 512);
    strength = clamp(strength, 0, 256);
    UiRect b = bounds(clip, (long long)cx - radius, (long long)cy - radius, (long long)cx + radius + 1, (long long)cy + radius + 1);
    if (!c || b.w <= 0 || !strength)
        return;
    long long r2 = (long long)radius * radius;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long dx = x - cx, dy = y - cy, d2 = dx * dx + dy * dy;
            if (d2 >= r2)
                continue;
            /* (1 - d2/r2)^2: bright core, long soft edge */
            long long k = 256 - d2 * 256 / r2;
            c->px[y][x] = add(c->px[y][x], scaled(color, (int)(k * k / 256 * strength / 256)));
        }
}

void kit_ring(Canvas *c, UiRect clip, int cx, int cy, int radius, int thickness, unsigned int color, int strength)
{
    radius = clamp(radius, 0, 1024);
    thickness = clamp(thickness, 1, 256);
    strength = clamp(strength, 0, 256);
    int outer = radius + thickness;
    UiRect b = bounds(clip, (long long)cx - outer, (long long)cy - outer, (long long)cx + outer + 1, (long long)cy + outer + 1);
    if (!c || b.w <= 0 || !strength)
        return;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long dx = x - cx, dy = y - cy;
            /* distance in sixteenths of a pixel from the ring's middle line */
            int d = isqrt((dx * dx + dy * dy) * 256), off = d - radius * 16;
            if (off < 0)
                off = -off;
            int half = thickness * 8;
            if (off >= half)
                continue;
            c->px[y][x] = add(c->px[y][x], scaled(color, (half - off) * 256 / half * strength / 256));
        }
}

int kit_shockwave(Canvas *c, UiRect clip, int cx, int cy, int tick, int duration, int max_radius, unsigned int color)
{
    if (tick < 0 || duration <= 0 || tick >= duration)
        return 0;
    max_radius = clamp(max_radius, 1, 1024);
    /* fast at first, slowing: 1 - (1 - t)^2 */
    long long left = duration - tick;
    int radius = (int)(max_radius - max_radius * left / duration * left / duration);
    int thickness = 2 + (int)(max_radius / 6 * left / duration);
    kit_ring(c, clip, cx, cy, radius, thickness, color, (int)(256 * left / duration));
    return 1;
}

void kit_rays(Canvas *c, UiRect clip, int cx, int cy, int radius, int count, unsigned int tick, int period,
              unsigned int color, int strength)
{
    radius = clamp(radius, 1, 512);
    count = clamp(count, 1, 32);
    strength = clamp(strength, 0, 256);
    UiRect b = bounds(clip, (long long)cx - radius, (long long)cy - radius, (long long)cx + radius + 1, (long long)cy + radius + 1);
    if (!c || b.w <= 0 || !strength)
        return;
    int turn = period > 0 ? (int)((unsigned long long)(tick % (unsigned int)period) * 1024 / (unsigned int)period) : 0;
    int ca = kit_vfx_cos(turn), sa = kit_vfx_sin(turn);
    long long r2 = (long long)radius * radius;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long dx = x - cx, dy = y - cy, d2 = dx * dx + dy * dy;
            if (d2 >= r2 || d2 == 0)
                continue;
            /* the point turned back by the rays' angle, then which ray's wedge it is in:
             * an octant-wise angle from the larger and smaller of |x|, |y| */
            long long rx = (dx * ca + dy * sa) / 256, ry = (dy * ca - dx * sa) / 256;
            long long ax = rx < 0 ? -rx : rx, ay = ry < 0 ? -ry : ry;
            long long big = ax > ay ? ax : ay, small = ax > ay ? ay : ax;
            int a = big ? (int)(small * 128 / big) : 0; /* 0..128 over an eighth turn (close to linear) */
            if (ax < ay)
                a = 256 - a;
            if (rx < 0)
                a = 512 - a;
            if (ry < 0)
                a = 1024 - a;
            int wedge = 1024 / count, in = a % wedge, mid = wedge / 2;
            int k = in < mid ? in : wedge - in; /* 0 at a wedge's edge, mid at its middle */
            if (k * 2 < mid || mid <= 0)
                continue;
            long long fade = 256 - d2 * 256 / r2;
            c->px[y][x] = add(c->px[y][x], scaled(color, (int)((k * 2 - mid) * 256 / mid * fade / 256 * strength / 256)));
        }
}

typedef struct {
    Canvas *c;
    UiRect clip;
    int additive;
} Pen;

static void dot(const Pen *p, long long x, long long y, unsigned int color)
{
    if (x < p->clip.x || y < p->clip.y || x >= (long long)p->clip.x + p->clip.w || y >= (long long)p->clip.y + p->clip.h ||
        x < 0 || y < 0 || x >= UI_W || y >= UI_H)
        return;
    unsigned int *px = &p->c->px[y][x];
    *px = p->additive ? add(*px, color) : over(*px, color);
}

static void block(const Pen *p, long long x, long long y, int w, int h, unsigned int color)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
            dot(p, x + i, y + j, color);
}

/* The angle of DX, DY, 0..1023, clockwise on screen from +x: octant-wise
 * from the smaller over the larger of |dx|, |dy| (close to linear). */
static int angle_of(long long dx, long long dy)
{
    long long ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
    long long big = ax > ay ? ax : ay, small = ax > ay ? ay : ax;
    int a = big ? (int)(small * 128 / big) : 0;
    if (ax < ay)
        a = 256 - a;
    if (dx < 0)
        a = 512 - a;
    if (dy < 0)
        a = 1024 - a;
    return a & 1023;
}

int kit_slash(Canvas *c, UiRect clip, int cx, int cy, int radius, int from, int sweep, int tick, int duration,
              unsigned int color)
{
    if (tick < 0 || duration <= 0 || tick >= duration || sweep == 0)
        return 0;
    radius = clamp(radius, 2, 512);
    sweep = clamp(sweep, -1024, 1024);
    int span = sweep < 0 ? -sweep : sweep, thick = 2 + radius / 5;
    UiRect b = bounds(clip, (long long)cx - radius - thick, (long long)cy - radius - thick, (long long)cx + radius + thick + 1,
                      (long long)cy + radius + thick + 1);
    if (!c || b.w <= 0)
        return 1;
    /* the edge crosses the whole sweep in the first 60 percent of the time; the tail follows in the last 60 */
    long long head = (long long)span * tick * 5 / ((long long)duration * 3), tail = (long long)span * (tick * 5LL - duration * 2LL) / ((long long)duration * 3);
    if (head > span)
        head = span;
    if (tail < 0)
        tail = 0;
    if (head <= tail)
        return 1;
    from %= 1024;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long dx = x - cx, dy = y - cy;
            /* how far along the sweep this pixel is */
            int along = angle_of(dx, dy) - from;
            if (sweep < 0)
                along = -along;
            along = ((along % 1024) + 1024) % 1024;
            if (along < tail || along > head)
                continue;
            /* thickest just behind the edge, a point at the tail */
            long long p = (along - tail) * 256 / (head - tail);
            long long width = (long long)thick * 16 * p / 256;
            int d = isqrt((dx * dx + dy * dy) * 256), off = d - radius * 16;
            /* the crescent's inside edge is softer than its outside */
            if (off > 0 ? off * 3 >= width : -off >= width)
                continue;
            long long k = off > 0 ? 256 - off * 3 * 256 / (width + 1) : 256 - (long long)-off * 256 / (width + 1);
            c->px[y][x] = add(c->px[y][x], scaled(color, (int)(k * (64 + p * 192 / 256) / 256)));
        }
    return 1;
}

void kit_bolt(Canvas *c, UiRect clip, int x0, int y0, int x1, int y1, unsigned int seed, unsigned int color, int strength)
{
    enum { POINTS = 17 };
    strength = clamp(strength, 0, 256);
    if (!c || !strength || x0 < -4096 || y0 < -4096 || x1 < -4096 || y1 < -4096 || x0 > 4096 || y0 > 4096 || x1 > 4096 || y1 > 4096)
        return;
    int px[POINTS], py[POINTS];
    int dx = x1 - x0, dy = y1 - y0, length = isqrt((long long)dx * dx + (long long)dy * dy);
    int sway = length / 8 + 2;
    for (int i = 0; i < POINTS; i++) {
        /* off the straight line, most in the middle, none at the ends */
        int side = (int)(hash(seed * 0x9e3779b9u + (unsigned int)i) % (unsigned int)(2 * sway + 1)) - sway;
        int taper = i < POINTS / 2 ? i : POINTS - 1 - i;
        side = side * (taper > 3 ? 3 : taper) / 3;
        px[i] = x0 + dx * i / (POINTS - 1) + (length ? -dy * side / length : 0);
        py[i] = y0 + dy * i / (POINTS - 1) + (length ? dx * side / length : 0);
    }
    Pen pen = {c, clip, 1};
    unsigned int halo = scaled(color, strength * 70 / 256), core = scaled(between(color, 0xffffffffu, 160), strength);
    for (int i = 0; i + 1 < POINTS; i++) {
        int sx = px[i + 1] - px[i], sy = py[i + 1] - py[i];
        int steps = (sx < 0 ? -sx : sx) > (sy < 0 ? -sy : sy) ? (sx < 0 ? -sx : sx) : (sy < 0 ? -sy : sy);
        for (int k = 0; k < (steps > 0 ? steps : 1); k++) {
            int x = px[i] + (steps ? sx * k / steps : 0), y = py[i] + (steps ? sy * k / steps : 0);
            dot(&pen, x - 1, y, halo), dot(&pen, x + 1, y, halo), dot(&pen, x, y - 1, halo), dot(&pen, x, y + 1, halo);
            dot(&pen, x, y, core);
        }
    }
    /* a soft light along it */
    for (int i = 0; i < POINTS; i += 4)
        kit_glow(c, clip, px[i], py[i], 10 + length / 16, color, strength / 4);
}

void kit_bloom(Canvas *c, UiRect clip, UiRect r, int threshold, int radius, int strength)
{
    static Canvas bright;
    threshold = clamp(threshold, 0, 255);
    strength = clamp(strength, 0, 256);
    UiRect b = bounds(clip, r.x, r.y, (long long)r.x + (r.w > 0 ? r.w : 0), (long long)r.y + (r.h > 0 ? r.h : 0));
    if (!c || b.w <= 0 || !strength)
        return;
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            unsigned int p = c->px[y][x];
            unsigned int luma = ((p & 0xff) * 77 + (p >> 8 & 0xff) * 150 + (p >> 16 & 0xff) * 29) >> 8;
            /* only the light itself: alpha 0 so the sum stays a pure addition */
            bright.px[y][x] = luma > (unsigned int)threshold ? (p & 0x00ffffffu) | 0xff000000u : 0xff000000u;
        }
    kit_fx_blur(&bright, b, b, clamp(radius, 1, 8), 2);
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++)
        {
            /* light cannot be brighter than the pixel is solid */
            unsigned int p = add(c->px[y][x], scaled(bright.px[y][x] & 0x00ffffffu, strength)), al = p >> 24, out = al << 24;
            for (int shift = 0; shift < 24; shift += 8)
                out |= ((p >> shift & 0xff) > al ? al : (p >> shift & 0xff)) << shift;
            c->px[y][x] = out;
        }
}

void kit_zoom(Canvas *c, UiRect clip, UiRect r, int cx, int cy, int scale)
{
    static Canvas copy;
    scale = clamp(scale, 256, 2048);
    UiRect b = bounds(clip, r.x, r.y, (long long)r.x + (r.w > 0 ? r.w : 0), (long long)r.y + (r.h > 0 ? r.h : 0));
    if (!c || b.w <= 0 || scale == 256)
        return;
    cx = clamp(cx, b.x, b.x + b.w - 1), cy = clamp(cy, b.y, b.y + b.h - 1);
    for (int y = b.y; y < b.y + b.h; y++)
        memcpy(&copy.px[y][b.x], &c->px[y][b.x], (size_t)b.w * sizeof c->px[0][0]);
    for (int y = b.y; y < b.y + b.h; y++) {
        /* the source row and column under this pixel's centre; always inside B since scale >= 1 */
        int sy = clamp(cy + (int)(((long long)(y - cy) * 256) / scale), b.y, b.y + b.h - 1);
        for (int x = b.x; x < b.x + b.w; x++) {
            int sx = clamp(cx + (int)(((long long)(x - cx) * 256) / scale), b.x, b.x + b.w - 1);
            c->px[y][x] = copy.px[sy][sx];
        }
    }
}

void kit_aberration(Canvas *c, UiRect clip, UiRect r, int amount)
{
    amount = clamp(amount, 0, 16);
    UiRect b = bounds(clip, r.x, r.y, (long long)r.x + (r.w > 0 ? r.w : 0), (long long)r.y + (r.h > 0 ? r.h : 0));
    if (!c || b.w <= 0 || !amount)
        return;
    unsigned int row[UI_W];
    for (int y = b.y; y < b.y + b.h; y++) {
        memcpy(&row[b.x], &c->px[y][b.x], (size_t)b.w * sizeof row[0]);
        for (int x = b.x; x < b.x + b.w; x++) {
            unsigned int here = row[x], red = row[clamp(x - amount, b.x, b.x + b.w - 1)], blue = row[clamp(x + amount, b.x, b.x + b.w - 1)];
            unsigned int al = here >> 24, rv = red & 0xff, bv = blue >> 16 & 0xff;
            /* a channel cannot outshine its pixel's own coverage */
            c->px[y][x] = (here & 0xff00ff00u) | (rv > al ? al : rv) | (bv > al ? al : bv) << 16;
        }
    }
}

void kit_speedlines(Canvas *c, UiRect clip, UiRect r, int cx, int cy, int inner, int count, unsigned int tick,
                    unsigned int color, int strength)
{
    count = clamp(count, 1, 128);
    inner = clamp(inner, 0, 2048);
    strength = clamp(strength, 0, 256);
    UiRect b = bounds(clip, r.x, r.y, (long long)r.x + (r.w > 0 ? r.w : 0), (long long)r.y + (r.h > 0 ? r.h : 0));
    if (!c || b.w <= 0 || !strength)
        return;
    cx = clamp(cx, -4096, 4096), cy = clamp(cy, -4096, 4096);
    /* each streak: where round the circle it lies, how wide it is and how near the middle it starts,
     * all new every other tick */
    int at[128], half[128], start[128];
    for (int i = 0; i < count; i++) {
        unsigned int h = hash((tick / 2) * 0x9e3779b9u + (unsigned int)i * 0x85ebca6bu);
        at[i] = (int)(h & 1023);
        half[i] = 2 + (int)(h >> 10 & 7);
        start[i] = inner + (int)(h >> 14 & 63);
    }
    for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++) {
            long long dx = x - cx, dy = y - cy;
            int d = isqrt(dx * dx + dy * dy), a = angle_of(dx, dy), best = 0;
            if (d < inner)
                continue;
            for (int i = 0; i < count; i++) {
                int off = a - at[i];
                if (off < 0)
                    off = -off;
                if (off > 512)
                    off = 1024 - off;
                if (off >= half[i] || d < start[i])
                    continue;
                /* a point at its near end, widening outwards */
                int k = (half[i] - off) * 256 / half[i], grow = d - start[i] > 48 ? 256 : (d - start[i]) * 256 / 48;
                k = k * grow / 256;
                best = k > best ? k : best;
            }
            if (best)
                c->px[y][x] = add(c->px[y][x], scaled(color, best * strength / 256));
        }
}

/* ------------------------------------------------------------ particles */

static const struct {
    int count, life, additive, once;
    unsigned int color[2];
} kinds[KIT_PARTICLE_COUNT] = {
    {24, 48, 1, 0, {UI_RGBA(255, 255, 255, 255), UI_RGBA(255, 232, 150, 255)}},  /* sparkle */
    {28, 110, 1, 0, {UI_RGBA(255, 150, 40, 255), UI_RGBA(255, 228, 120, 255)}},  /* embers */
    {30, 240, 1, 0, {UI_RGBA(255, 244, 214, 255), UI_RGBA(200, 220, 255, 255)}}, /* motes */
    {70, 36, 0, 0, {UI_RGBA(150, 180, 230, 255), UI_RGBA(210, 225, 250, 255)}},  /* rain */
    {60, 260, 0, 0, {UI_RGBA(255, 255, 255, 255), UI_RGBA(214, 228, 245, 255)}}, /* snow */
    {48, 150, 0, 0, {UI_RGBA(255, 90, 90, 255), UI_RGBA(90, 170, 255, 255)}},    /* confetti */
    {14, 70, 1, 0, {UI_RGBA(120, 255, 150, 255), UI_RGBA(220, 255, 200, 255)}},  /* heal */
    {36, 44, 1, 1, {UI_RGBA(255, 240, 170, 255), UI_RGBA(255, 150, 60, 255)}},   /* burst */
    {14, 30, 0, 1, {UI_RGBA(214, 200, 176, 255), UI_RGBA(160, 148, 130, 255)}},  /* dust */
};

KitEmitter kit_emitter(KitParticleKind kind, UiRect area)
{
    KitEmitter e;
    memset(&e, 0, sizeof e);
    if (kind < 0 || kind >= KIT_PARTICLE_COUNT)
        kind = KIT_PARTICLE_SPARKLE;
    e.kind = kind;
    e.area = area;
    e.count = kinds[kind].count;
    e.seed = 1;
    e.color[0] = kinds[kind].color[0], e.color[1] = kinds[kind].color[1];
    e.life = kinds[kind].life;
    e.speed = 256;
    e.size = 1;
    e.additive = kinds[kind].additive;
    return e;
}

int kit_emitter_duration(const KitEmitter *e)
{
    if (!e || e->kind < 0 || e->kind >= KIT_PARTICLE_COUNT || !kinds[e->kind].once)
        return 0;
    return e->life > 0 ? e->life : kinds[e->kind].life;
}

/* A plus of ARM pixels each way, the centre brighter than the arms. */
static void plus(const Pen *p, long long x, long long y, int arm, unsigned int color)
{
    dot(p, x, y, color);
    for (int k = 1; k <= arm; k++) {
        unsigned int dim = scaled(color, 256 - k * 200 / (arm + 1));
        dot(p, x - k, y, dim), dot(p, x + k, y, dim), dot(p, x, y - k, dim), dot(p, x, y + k, dim);
    }
}

/* 0 at both ends of a life, 256 in the middle part. */
static int envelope(int t, int life, int in, int out)
{
    if (t < in && in > 0)
        return t * 256 / in;
    if (t >= life - out && out > 0)
        return (life - t) * 256 / out;
    return 256;
}

int kit_particles(Canvas *c, UiRect clip, const KitEmitter *e, int tick)
{
    if (!c || !e || e->kind < 0 || e->kind >= KIT_PARTICLE_COUNT || e->area.w <= 0 || e->area.h <= 0 || tick < 0)
        return 0;
    Pen pen = {c, clip, e->additive};
    int count = clamp(e->count, 1, 512), life = clamp(e->life > 0 ? e->life : kinds[e->kind].life, 2, 100000);
    int speed = clamp(e->speed > 0 ? e->speed : 256, 16, 4096), size = clamp(e->size > 0 ? e->size : 1, 1, 4);
    int once = kinds[e->kind].once, alive = 0;
    long long w = e->area.w, h = e->area.h, ax = e->area.x, ay = e->area.y;
    long long now = (long long)tick * speed / 256;
    if (once && now >= life)
        return 0;
    for (int i = 0; i < count; i++) {
        unsigned int h0 = hash(e->seed * 0x9e3779b9u + (unsigned int)i), h1 = hash(h0 + 0x85ebca6bu), h2 = hash(h1 + 0xc2b2ae35u);
        /* a looping particle is born at its own moment of the period and reborn each period,
         * somewhere new each time */
        long long t = once ? now : (now + h0 % (unsigned int)life) % life;
        unsigned int round = once ? 0 : (unsigned int)((now + h0 % (unsigned int)life) / life);
        unsigned int r1 = hash(h1 + round * 0x27d4eb2fu), r2 = hash(h2 + round * 0x165667b1u);
        unsigned int color = between(e->color[0], e->color[1], (int)(r2 >> 8 & 0xff));
        long long x = ax + r1 % (unsigned int)w, y = ay + (r1 >> 12) % (unsigned int)h;
        int k = 256;
        switch (e->kind) {
        case KIT_PARTICLE_SPARKLE: {
            int local = life / 3 > 3 ? life / 3 : 3;
            if (t >= local)
                continue;
            k = envelope((int)t, local, local / 2, local / 2);
            plus(&pen, x, y, (k > 170 ? 2 : 1) + size - 1, scaled(color, k));
            break;
        }
        case KIT_PARTICLE_EMBERS:
            y = ay + h - 1 - t * (h + 8) / life;
            x += kit_vfx_sin((int)(t * 6 + (r2 & 1023))) * 5 / 256;
            k = envelope((int)t, life, life / 8, life / 3);
            block(&pen, x, y, size, size, scaled(color, k));
            block(&pen, x, y + size, size, size, scaled(color, k / 3)); /* a short cooling tail */
            break;
        case KIT_PARTICLE_MOTES:
            x += kit_vfx_sin((int)(t * 1024 / life + (r2 & 1023))) * 10 / 256;
            y += kit_vfx_cos((int)(t * 1024 / life + (r2 >> 10 & 1023))) * 6 / 256;
            k = envelope((int)t, life, life / 4, life / 4) * (64 + (int)(r2 >> 20 & 127)) / 256;
            block(&pen, x, y, size, size, scaled(color, k));
            break;
        case KIT_PARTICLE_RAIN: {
            long long fall = t * (h + 16) / life;
            x = ax + (r1 % (unsigned int)(w + h / 3)) - fall / 3;
            y = ay - 8 + fall;
            for (int s = 0; s < 5 + size; s++)
                if (x - s / 3 >= ax && x - s / 3 < ax + w && y + s >= ay && y + s < ay + h)
                    dot(&pen, x - s / 3, y + s, scaled(color, 90 + s * 20));
            break;
        }
        case KIT_PARTICLE_SNOW:
            y = ay - 2 + t * (h + 4) / life;
            x += kit_vfx_sin((int)(t * 5 + (r2 & 1023))) * 8 / 256;
            if (x >= ax && x < ax + w && y >= ay && y < ay + h)
                block(&pen, x, y, size + (int)(r2 >> 28 & 1), size + (int)(r2 >> 28 & 1), color);
            break;
        case KIT_PARTICLE_CONFETTI: {
            y = ay - 4 + t * (h + 8) / life;
            x += kit_vfx_sin((int)(t * 9 + (r2 & 1023))) * 12 / 256;
            /* tumbling: the fleck's width swings between 1 and its size */
            int width = 1 + (kit_vfx_sin((int)(t * 40 + (r2 >> 10 & 1023))) + 256) * (1 + size) / 512;
            static const unsigned int extra[4] = {UI_RGBA(255, 220, 80, 255), UI_RGBA(120, 230, 140, 255), UI_RGBA(230, 130, 255, 255),
                                                  UI_RGBA(255, 255, 255, 255)};
            if (r2 & 0x40000000u)
                color = extra[r2 >> 26 & 3];
            if (y >= ay && y < ay + h)
                block(&pen, x, y, width, 1 + size, color);
            break;
        }
        case KIT_PARTICLE_HEAL:
            y = ay + h - 1 - t * h / life;
            x += kit_vfx_sin((int)(t * 8 + (r2 & 1023))) * 3 / 256;
            k = envelope((int)t, life, life / 6, life / 2);
            plus(&pen, x, y, size, scaled(color, k));
            break;
        case KIT_PARTICLE_BURST: {
            int angle = (int)(r1 & 1023), reach = 24 + (int)(r1 >> 10 & 63);
            /* out fast then slowing, with gravity pulling down */
            long long left = life - t, out = reach - reach * left / life * left / life;
            x = ax + w / 2 + kit_vfx_cos(angle) * out / 256;
            y = ay + h / 2 + kit_vfx_sin(angle) * out / 256 + t * t * 14 / ((long long)life * life / 4 + 1) / 4;
            k = (int)(left * 256 / life);
            if (size > 1 || (r2 & 3) == 0)
                plus(&pen, x, y, size, scaled(color, k));
            else
                dot(&pen, x, y, scaled(color, k));
            break;
        }
        default: { /* dust */
            int angle = (int)(r1 & 1023), reach = 10 + (int)(r1 >> 10 & 15);
            long long left = life - t, out = reach - reach * left / life * left / life;
            x = ax + w / 2 + kit_vfx_cos(angle) * out / 256;
            y = ay + h / 2 - (kit_vfx_sin(angle) < 0 ? -kit_vfx_sin(angle) : kit_vfx_sin(angle)) * out / 700 - t / 6;
            k = (int)(left * 200 / life);
            int puff = 1 + size + (int)(t * 2 / life);
            block(&pen, x - puff / 2, y - puff / 2, puff, puff, scaled(color, k));
            break;
        }
        }
        alive++;
    }
    return alive;
}

/* -------------------------------------------------------------- pop-ups */

int kit_popup_at(KitPopupKind kind, int tick, int *dx, int *dy, int *alpha)
{
    int x = 0, y = 0, a = 0, shown = tick >= 0 && tick < KIT_POPUP_TICKS;
    if (shown) {
        a = tick >= KIT_POPUP_TICKS - 12 ? (KIT_POPUP_TICKS - tick) * 255 / 12 : 255;
        switch (kind) {
        case KIT_POPUP_HEAL:
            y = -(tick * 22 / KIT_POPUP_TICKS) - 4;
            break;
        case KIT_POPUP_MISS:
            x = tick * 10 / KIT_POPUP_TICKS;
            y = -6 - tick * 6 / KIT_POPUP_TICKS;
            a = a * 200 / 255;
            break;
        case KIT_POPUP_CRITICAL:
        default: {
            /* a hop: up and back over the first 18 ticks, a smaller bounce over the next 10, then rest */
            int big = kind == KIT_POPUP_CRITICAL ? 26 : 16;
            if (tick < 18)
                y = -big * kit_vfx_sin(tick * 512 / 18) / 256;
            else if (tick < 28)
                y = -(big / 4) * kit_vfx_sin((tick - 18) * 512 / 10) / 256;
            y -= 10;
            if (kind == KIT_POPUP_CRITICAL && tick < 10)
                x = (int)(hash((unsigned int)tick) % 5) - 2;
            break;
        }
        }
    }
    if (dx)
        *dx = x;
    if (dy)
        *dy = y;
    if (alpha)
        *alpha = a;
    return shown;
}

static unsigned int popup_tint(KitPopupKind kind)
{
    /* straight RGBA for KitPaint.tint */
    switch (kind) {
    case KIT_POPUP_HEAL: return 0xff90ff90u;
    case KIT_POPUP_CRITICAL: return 0xff60d8ffu;
    case KIT_POPUP_MISS: return 0xffc0c0c0u;
    default: return 0xffffffffu;
    }
}

int kit_popup_number(Canvas *c, UiRect clip, int x, int y, long value, KitPopupKind kind, int tick)
{
    int dx, dy, alpha;
    if (!kit_popup_at(kind, tick, &dx, &dy, &alpha))
        return 0;
    if (x < -100000 || y < -100000 || x > 100000 || y > 100000)
        return 1;
    KitNumber n;
    memset(&n, 0, sizeof n);
    n.min_digits = 1;
    n.align = KIT_CENTER;
    n.paint = kit_paint();
    n.paint.tint = popup_tint(kind);
    n.paint.alpha = alpha;
    kit_number(c, clip, x + dx, y + dy, KIT_DIGITS_BATTLE, value < 0 ? (value < -999999999L ? 999999999L : -value) : value > 999999999L ? 999999999L : value, &n);
    return 1;
}

int kit_popup_text(Canvas *c, UiRect clip, int x, int y, const char *markup, int ink, KitPopupKind kind, int tick)
{
    int dx, dy, alpha;
    if (!kit_popup_at(kind, tick, &dx, &dy, &alpha))
        return 0;
    if (!markup || x < -100000 || y < -100000 || x > 100000 || y > 100000)
        return 1;
    KitTextStyle s = kit_text_style(ink, KIT_CENTER);
    s.alpha = alpha > 0 ? alpha : 1;
    s.shadow = 1;
    kit_text_markup(c, clip, (UiRect){x + dx - 100, y + dy - 8, 200, 16}, markup, &s);
    return 1;
}
