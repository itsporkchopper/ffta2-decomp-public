#include "types.h"
extern u32 Rand_NextU32(u32 a);
typedef struct { u8 pad[6]; u16 f6; } S;

s16 Battle_RollScaledAiActionScore(S *s, s32 n)
{
    s32 t = n * s->f6 / 100;
    if (t == 0) return 1;
    return Rand_NextU32(0) % t + 1;
}
