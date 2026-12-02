#include "kit_anim.h"

#include <limits.h>
#include <math.h>
#include <stdlib.h>

#include "kit.h"

/* V clamped to int: the arithmetic below runs in long long, as frame
 * counts and offsets may be any int. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

enum { SIN_TABLE = 0x02114774 }; /* gFxSinCosTable: 4096 pairs of s16 sin, cos */

static int table(unsigned int angle, int cosine)
{
    unsigned int i = (angle & 0xffff) >> 4;
    const unsigned char *p = kit_static(SIN_TABLE + 4 * i + (cosine ? 2 : 0), 2);
    if (p)
        return (short)(p[0] | p[1] << 8);
    double a = (double)i * 6.283185307179586 / 4096.0;
    return (int)lround((cosine ? cos(a) : sin(a)) * 4096.0);
}

int kit_sin(unsigned int angle) { return table(angle, 0); }
int kit_cos(unsigned int angle) { return table(angle, 1); }

int kit_wave(int mode, unsigned int tick)
{
    mode &= 3;
    if (mode == 0)
        return 0;
    /* phase limits {6, 10, 8} (UiDigitAndImagePhasePresets.c:9-13) */
    unsigned int t = tick % 24, angle;
    if (t < 6)
        angle = t * 0x4000 / 6;
    else if (t < 16)
        angle = (10 - (t - 6)) * 0x4000 / 10;
    else
        angle = 0;
    int offset = kit_sin(angle) * 4 / 4096;
    return mode == 1 ? -offset : offset;
}

int kit_pulse_opacity(unsigned int tick)
{
    int countdown = 36 - (int)(tick % 37);
    if (countdown >= 24)
        return 0;
    return kit_sin((unsigned int)(countdown * 0x8000 / 24)) * 31 / 4096;
}

const KitTransition KIT_TRANSITION_TEXT_PANEL = {6, 128, 0, 0};
const KitTransition KIT_TRANSITION_NUMBER = {8, -40, 0, 1};
const KitTransition KIT_TRANSITION_FACE = {6, -128, 0, 0};
const KitTransition KIT_TRANSITION_FORECAST = {6, 0, 88, 0};
const KitTransition KIT_TRANSITION_FADE = {8, 0, 0, 1};
const KitTransition KIT_TRANSITION_GROWTH = {4, 0, 0, 1};
const KitTransition KIT_TRANSITION_LIST_UP = {8, 0, 144, 0};
const KitTransition KIT_TRANSITION_PAGE_ROW = {8, -96, 0, 0};
const KitTransition KIT_TRANSITION_PARTY_SIDE = {4, 128, 0, 0};

int kit_transition(KitTransition t, int elapsed, int hiding, int *dx, int *dy, int *opacity)
{
    int running = t.frames > 0 && elapsed >= 0 && elapsed < t.frames;
    int c;
    if (running) {
        int k = hiding ? t.frames - elapsed : elapsed;
        c = kit_sin((unsigned int)(0x4000LL * k / t.frames));
    } else {
        c = hiding && elapsed >= 0 ? 0 : 4096;
        if (elapsed < 0)
            c = hiding ? 4096 : 0;
    }
    if (dx)
        *dx = sat(t.dx - (long long)t.dx * c / 4096);
    if (dy)
        *dy = sat(t.dy - (long long)t.dy * c / 4096);
    if (opacity)
        *opacity = t.fade ? 128 * c / 4096 : (hiding && !running && elapsed >= 0 ? 0 : 128);
    return running;
}

void kit_sequence_tween(int flags, int k, int d, int dx, int dy, int *x, int *y, int *opacity)
{
    if (d <= 0)
        d = 1;
    if (k < 0)
        k = 0;
    if (k > d)
        k = d;
    unsigned int angle = (unsigned int)(0x4000LL * k / d);
    int f = 0; /* fx12 share of the offset still to go */
    if (flags & 1)
        f = 4096 - kit_sin(angle);
    else if (flags & 2)
        f = 4096 - kit_cos(angle);
    if (x)
        *x = sat((long long)dx * f / 4096);
    if (y)
        *y = sat((long long)dy * f / 4096);
    if (opacity)
        *opacity = (int)(flags & 4 ? k * 128LL / d : flags & 8 ? 128 - k * 128LL / d : 128);
}

int kit_window_scale(int elapsed, int closing)
{
    if (elapsed < 0)
        elapsed = 0;
    if (!closing) {
        long long s = 0x300LL * elapsed;
        return s > 0x1000 ? 0x1000 : (int)s;
    }
    int s = 0x1000;
    for (int i = 0; i < elapsed && s > 0; i++)
        s = s > 0xd6 ? s - 0x300 : 0;
    return s < 0 ? 0 : s;
}

int kit_message_slide(int elapsed, int w, int right)
{
    if (elapsed < 0)
        elapsed = 0;
    if (right) {
        long long x = 0x100 - 0x18LL * elapsed, rest = 0x100LL - w;
        return sat(x < rest ? rest : x);
    }
    long long x = -(long long)w + 0x18LL * elapsed;
    return x > 0 ? 0 : sat(x);
}

int kit_list_slide(int elapsed, int rest_x, int w, int from_right)
{
    long long moving = (long long)elapsed - 5;
    if (moving < 0)
        moving = 0;
    if (from_right) {
        long long x = 0x100 - 16 * moving;
        return x < rest_x ? rest_x : (int)x;
    }
    long long x = -1LL - w + 16 * moving;
    return x > rest_x ? rest_x : sat(x);
}

int kit_more_marker(unsigned int tick)
{
    unsigned int phase = (tick * 0x7d0) & 0xffff;
    int off = ((kit_sin(phase) + 0x1000) * 0x1800 + 0x800) >> 12;
    return off >> 12;
}

int kit_cursor_bob(unsigned int tick)
{
    static const signed char bob[24] = {0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 4, 5, 5, 6, 6, 6, 3, 0, 0, 0};
    return bob[(tick % 42) >> 1];
}

int kit_grid_cursor_bob(unsigned int tick)
{
    unsigned int t = tick % 28;
    unsigned int angle;
    if (t < 8)
        angle = t * 0x4000 / 8;
    else if (t < 24)
        angle = (16 - (t - 8)) * 0x4000 / 16;
    else
        angle = 0;
    return -(kit_sin(angle) * 4 / 4096);
}

int kit_blink(unsigned int tick, int period)
{
    return period <= 0 || tick % (2u * (unsigned int)period) < (unsigned int)period;
}

int kit_unit_frame(unsigned int tick)
{
    static const int frames[4] = {0, 1, 0, 2};
    return frames[(tick / 13) % 4];
}

int kit_inline_step(unsigned int tick)
{
    return (int)(((tick % 240) >> 3) % 3);
}

int kit_fade_level(int from, int to, int frames, int tick)
{
    if (frames < 0)
        frames = 0;
    /* TICK steps of STEP from CURRENT, stopping at TARGET: in closed form
     * and long long (stepping a tick in the billions one by one hangs, and
     * FROM * 0x1000 passes the int range) */
    long long current = from * 0x1000LL, target = to * 0x1000LL;
    long long step = (target - current) / (frames + 1LL);
    if (tick > 0) {
        if (step == 0)
            current = target;
        else {
            long long need = (target - current) / step; /* steps that stay at or short of TARGET */
            current = tick > need ? target : current + tick * step;
        }
    }
    long long level = current / 0x1000;
    return level < -16 ? -16 : level > 16 ? 16 : (int)level;
}

int kit_pulse_strength(unsigned int tick, int gray)
{
    unsigned int phase = ((unsigned int)((long long)gray * 30 / 31) + tick) % 30;
    return (13 * kit_sin(phase * 0x10000 / 30) + 18 * 4096) >> 12;
}

/* FROM moved MOVE toward TO (UP when TO >= FROM); the result lies between
 * them, so it is a long, though MOVE itself may not be. */
static long toward(long from, unsigned long move, int up)
{
    if (move > (unsigned long)LONG_MAX) {
        from += up ? LONG_MAX : -LONG_MAX;
        move -= (unsigned long)LONG_MAX;
    }
    return up ? from + (long)move : from - (long)move;
}

long kit_count_step(long from, long to, int tick)
{
    /* the distance in unsigned long: TO - FROM may pass the long range */
    int up = to >= from;
    unsigned long span = up ? (unsigned long)to - (unsigned long)from : (unsigned long)from - (unsigned long)to;
    long steps = span < 20 ? (long)span : 20;
    if (steps == 0 || tick >= steps)
        return to;
    if (tick <= 0)
        return from;
    /* span * tick / steps without the product */
    unsigned long move = span / (unsigned long)steps * (unsigned long)tick +
                         span % (unsigned long)steps * (unsigned long)tick / (unsigned long)steps;
    return toward(from, move, up);
}

int kit_key_repeat(int held)
{
    if (held == 0)
        return 1;
    return held >= 17 && (held - 17) % 4 == 0;
}

int kit_reveal(int tick, int delay)
{
    if (!delay)
        return 1 << 20;
    return tick < 0 ? 0 : tick / 2 + 1;
}
