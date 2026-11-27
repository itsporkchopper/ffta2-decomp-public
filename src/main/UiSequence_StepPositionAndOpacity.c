#include "types.h"

typedef struct {
    u8 p0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 p1[0x4a];
    u8 f6a;
    u8 p2[0x19];
    s16 f84;
    s16 f86;
    u8 p3[0x1c];
    s32 fa4;
} O;

typedef struct {
    u16 flags;
    u16 n;
    s16 x;
    s16 y;
} D;

extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32 a, s32 b);

BOOL UiSequence_StepPositionAndOpacity(O *o, D *d)
{
    s32 dx;
    s32 dy;
    u16 a;
    s16 m;
    if (o == 0 || d == 0) {
        return 1;
    }
    if (o->fa4 >= d->n) {
        return 1;
    }
    o->fa4++;
    if (d->flags & 1) {
        if (o->fa4 == d->n) {
            dx = 0;
            dy = 0;
        } else {
            a = _s32_div_f(o->fa4 << 14, d->n);
            dx = d->x - ((d->x * gFxSinCosFirstQuadrantView[(a >> 4) * 2]) / 4096);
            dy = d->y - ((d->y * gFxSinCosFirstQuadrantView[(a >> 4) * 2]) / 4096);
        }
        o->f1c = o->f84 + dx;
        o->f1e = o->f86 + dy;
    } else if (d->flags & 2) {
        if (o->fa4 == d->n) {
            dx = d->x;
            dy = d->y;
        } else {
            a = _s32_div_f(o->fa4 << 14, d->n);
            m = 0x1000 - gFxSinCosFirstQuadrantView[(a >> 4) * 2 + 1];
            dx = (d->x * m) / 4096;
            dy = (d->y * m) / 4096;
        }
        o->f1c = o->f84 + dx;
        o->f1e = o->f86 + dy;
    }
    if (d->flags & 4) {
        o->f6a = _s32_div_f(o->fa4 << 7, d->n);
    } else if (d->flags & 8) {
        o->f6a = 0x80 - _s32_div_f(o->fa4 << 7, d->n);
    }
    return o->fa4 >= d->n;
}
