#include "types.h"
extern void Rand_GenerateScaledSignedOffsetPair(void *s, s32 *x, s32 *y);
extern s32 Battle_CalculateAiActionSignedScoreComponent(u32 a, void *s);
typedef struct { u8 p[0x14]; s32 f14; u8 p18[8]; u32 f20; } S;

void Battle_ApplyRandomizedAiActionScorePolarity(u32 a, S *s)
{
    s32 x, y, d, t;
    Rand_GenerateScaledSignedOffsetPair(s, &x, &y);
    d = Battle_CalculateAiActionSignedScoreComponent(a, s);
    if ((d > 0 && x < 0) || (d > 0 && y < 0) || (d < 0 && x > 0) || (d < 0 && y > 0)) {
        s->f20 |= 8;
        s->f14 *= -1;
        return;
    }
    t = x + (d + y);
    if (t == 0) {
        s->f14 = -1;
        return;
    }
    if (s->f20 & 1) {
        if (t >= 0) return;
        s->f14 *= -1;
    } else {
        if (t <= 0) return;
        s->f14 *= -1;
    }
}
