/* The dressed sprite: see kit_actor.h. */
#include "kit_actor.h"

#include <string.h>

#include "kit_draw.h"
#include "kit_vfx.h"

enum { CELL_W = KIT_ACTOR_CELL_W, CELL_H = KIT_ACTOR_CELL_H, PAD = 1 };

static Canvas scratch;

static int clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

KitActor kit_actor(int set, int anim, int palette, int flags)
{
    KitActor a;
    memset(&a, 0, sizeof a);
    a.set = set, a.anim = anim, a.palette = palette, a.flags = flags;
    a.scale_x = a.scale_y = KIT_ACTOR_ONE;
    a.shadow = 90;
    a.alpha = 255;
    a.flash_color = 0xffffffffu;
    return a;
}

/* The sprite at TICK into CELL (CELL_W x CELL_H texels, draw point at
 * KIT_ACTOR_FOOT_*). Returns the count of texels with any alpha. */
static int take(const KitActor *a, unsigned int tick, unsigned int *cell)
{
    UiRect box = {0, 0, CELL_W, CELL_H};
    for (int y = 0; y < CELL_H; y++)
        memset(scratch.px[y], 0, CELL_W * sizeof scratch.px[0][0]);
    KitPaint paint = kit_paint();
    if (a->tint)
        paint.tint = a->tint;
    kit_sprite_draw(&scratch, box, KIT_ACTOR_FOOT_X, KIT_ACTOR_FOOT_Y, a->set, a->anim, tick, a->palette, a->flags, paint);
    int n = 0;
    for (int y = 0; y < CELL_H; y++)
        for (int x = 0; x < CELL_W; x++)
            n += (cell[y * CELL_W + x] = scratch.px[y][x]) >> 24 != 0;
    return n;
}

static void flash(unsigned int *cell, unsigned int color, int amount)
{
    amount = clamp(amount, 0, 256);
    if (!amount)
        return;
    for (int i = 0; i < CELL_W * CELL_H; i++) {
        unsigned int p = cell[i], a = p >> 24, out = a << 24;
        if (!a)
            continue;
        for (int shift = 0; shift < 24; shift += 8) {
            /* towards the colour at this texel's own coverage, so it stays premultiplied */
            int v = (int)((p >> shift) & 0xff), to = (int)(((color >> shift) & 0xff) * a / 255);
            out |= (unsigned int)(v + (to - v) * amount / 256) << shift;
        }
        cell[i] = out;
    }
}

static void gray(unsigned int *cell, int amount)
{
    amount = clamp(amount, 0, 256);
    for (int i = 0; amount && i < CELL_W * CELL_H; i++) {
        unsigned int p = cell[i], out = p & 0xff000000u;
        if (!(p >> 24))
            continue;
        int luma = (int)(((p & 0xff) * 77 + (p >> 8 & 0xff) * 150 + (p >> 16 & 0xff) * 29) >> 8);
        for (int shift = 0; shift < 24; shift += 8) {
            int v = (int)(p >> shift & 0xff);
            out |= (unsigned int)(v + (luma - v) * amount / 256) << shift;
        }
        cell[i] = out;
    }
}

static void dissolve(unsigned int *cell, int amount)
{
    static const unsigned char bayer[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    amount = clamp(amount, 0, 256);
    for (int y = 0; amount && y < CELL_H; y++)
        for (int x = 0; x < CELL_W; x++)
            if (bayer[y & 3][x & 3] * 16 < amount)
                cell[y * CELL_W + x] = 0;
}

static void outline(unsigned int *cell, unsigned int color)
{
    static unsigned char solid[CELL_H][CELL_W];
    for (int y = 0; y < CELL_H; y++)
        for (int x = 0; x < CELL_W; x++)
            solid[y][x] = cell[y * CELL_W + x] >> 24 >= 128;
    for (int y = 0; y < CELL_H; y++)
        for (int x = 0; x < CELL_W; x++) {
            if (cell[y * CELL_W + x] >> 24)
                continue;
            int near = 0;
            for (int dy = -1; dy <= 1 && !near; dy++)
                for (int dx = -1; dx <= 1 && !near; dx++)
                    near = y + dy >= 0 && y + dy < CELL_H && x + dx >= 0 && x + dx < CELL_W && solid[y + dy][x + dx];
            if (near)
                cell[y * CELL_W + x] = color;
        }
}

/* CELL with its draw point at X, Y, scaled. */
static void put(Canvas *c, UiRect clip, int x, int y, const unsigned int *cell, int sx, int sy, KitPaint paint)
{
    UiImage img = {CELL_W, CELL_H, cell};
    int w = CELL_W * sx / 256, h = CELL_H * sy / 256;
    if (w <= 0 || h <= 0)
        return;
    kit_blit(c, clip, (UiRect){x - KIT_ACTOR_FOOT_X * sx / 256, y - KIT_ACTOR_FOOT_Y * sy / 256, w, h}, &img,
             (UiRect){0, 0, CELL_W, CELL_H}, paint);
}

/* A soft ellipse on the ground. */
static void ground_shadow(Canvas *c, UiRect clip, int cx, int cy, int rx, int ry, int alpha)
{
    if (rx <= 0 || ry <= 0 || alpha <= 0)
        return;
    for (int y = -ry; y <= ry; y++)
        for (int x = -rx; x <= rx; x++) {
            long long d = (long long)x * x * 256 / ((long long)rx * rx) + (long long)y * y * 256 / ((long long)ry * ry);
            if (d >= 256)
                continue;
            long long px = (long long)cx + x, py = (long long)cy + y;
            if (px < clip.x || py < clip.y || px >= (long long)clip.x + clip.w || py >= (long long)clip.y + clip.h || px < 0 ||
                py < 0 || px >= UI_W || py >= UI_H)
                continue;
            /* full to half way out, then falling off */
            unsigned int a = (unsigned int)(d < 128 ? alpha : alpha * (256 - d) / 128), *p = &c->px[py][px], out = 0;
            for (int shift = 0; shift < 24; shift += 8)
                out |= ((((*p >> shift) & 0xff) * (255 - a) + 127) / 255) << shift;
            unsigned int da = *p >> 24;
            *p = out | (a + (da * (255 - a) + 127) / 255) << 24;
        }
}

int kit_actor_draw(Canvas *c, UiRect clip, int x, int y, const KitActor *a, unsigned int tick)
{
    static unsigned int cell[CELL_W * CELL_H];
    if (!c || !a || a->hidden || x < -100000 || y < -100000 || x > 100000 || y > 100000)
        return 0;
    int sx = clamp(a->scale_x ? a->scale_x : 256, 16, 256 * 8), sy = clamp(a->scale_y ? a->scale_y : 256, 16, 256 * 8);
    int lift = clamp(a->lift, 0, 4096), alpha = clamp(a->alpha ? a->alpha : 255, 0, 255);
    KitPaint paint = kit_paint();

    if (a->shadow > 0) {
        /* smaller and fainter the higher the sprite is */
        int k = 256 - clamp(lift * 3, 0, 160);
        ground_shadow(c, clip, x, y + KIT_SPRITE_ORIGIN_Y * sy / 256 - 2 * sy / 256, 9 * sx / 256 * k / 256, 4 * sy / 256 * k / 256,
                      clamp(a->shadow, 0, 255) * alpha / 255 * k / 256);
    }
    int trail = clamp(a->trail, 0, KIT_ACTOR_TRAIL_MAX);
    for (int i = trail; i >= 1; i--) {
        KitActor ghost = *a;
        if (a->trail_tint)
            ghost.tint = a->trail_tint;
        unsigned int back = (unsigned int)(clamp(a->trail_ticks, 0, 600) * i);
        if (!take(&ghost, tick >= back ? tick - back : 0, cell))
            continue;
        paint.alpha = alpha * (trail + 1 - i) / (trail + 1) * 150 / 255;
        put(c, clip, x - clamp(a->trail_dx, -256, 256) * i, y - lift - clamp(a->trail_dy, -256, 256) * i, cell, sx, sy, paint);
    }
    if (!take(a, tick, cell))
        return 0;
    gray(cell, a->gray);
    flash(cell, a->flash_color | 0xff000000u, a->flash);
    dissolve(cell, a->dissolve);
    if (a->outline >> 24)
        outline(cell, a->outline);
    paint.alpha = alpha;
    put(c, clip, x, y - lift, cell, sx, sy, paint);
    return 1;
}

int kit_actor_hop(int x0, int y0, int x1, int y1, int tick, int duration, int hop_ticks, int height, int *x, int *y,
                  int *lift)
{
    int moving = tick >= 0 && duration > 0 && tick < duration, up = 0;
    long long px = x1, py = y1;
    if (tick < 0 || duration <= 0)
        px = duration <= 0 ? x1 : x0, py = duration <= 0 ? y1 : y0;
    else if (moving) {
        px = x0 + ((long long)x1 - x0) * tick / duration;
        py = y0 + ((long long)y1 - y0) * tick / duration;
        if (hop_ticks > 0 && height > 0)
            up = (int)((long long)clamp(height, 0, 4096) * kit_vfx_sin((int)((long long)(tick % hop_ticks) * 512 / hop_ticks)) / 256);
    }
    if (x)
        *x = (int)px;
    if (y)
        *y = (int)py;
    if (lift)
        *lift = up;
    return moving;
}

void kit_actor_squash(int tick, int duration, int amount, int *scale_x, int *scale_y)
{
    int sx = 256, sy = 256;
    if (tick >= 0 && duration > 0 && tick < duration) {
        /* one decaying swing: flat first, then tall */
        int k = (int)((long long)clamp(amount, 0, 200) * (duration - tick) / duration * kit_vfx_cos((int)((long long)tick * 1024 / duration)) / 256);
        sx = 256 + k, sy = 256 - k;
    }
    if (scale_x)
        *scale_x = sx;
    if (scale_y)
        *scale_y = sy;
}

int kit_actor_hit(int tick, int duration, int strength, int *flash_out, int *dx)
{
    int on = tick >= 0 && duration > 0 && tick < duration, f = 0, x = 0;
    if (on) {
        f = (int)(256LL * (duration - tick) / duration);
        x = (int)((long long)clamp(strength, -256, 256) * (duration - tick) / duration * kit_vfx_cos((int)((long long)tick * 1536 / duration)) / 256);
    }
    if (flash_out)
        *flash_out = f;
    if (dx)
        *dx = x;
    return on;
}

int kit_actor_bob(unsigned int tick, int period, int amount)
{
    if (period <= 0)
        return 0;
    return clamp(amount, 0, 4096) * (256 + kit_vfx_sin((int)((unsigned long long)(tick % (unsigned int)period) * 1024 / (unsigned int)period))) / 512;
}
