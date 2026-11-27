#include "types.h"
extern s32 Battle_RollScaledAiActionScore(u32 a, s32 n);
extern s32 func_02045748(u32 a);
typedef struct { u8 p[0x18]; u32 f18; u8 p1c[8]; u16 f24; s16 f26; } S;

s32 Battle_CalculateAiActionSignedScoreComponent(u32 a, S *s)
{
    u32 f = s->f18;
    if (f & 0x40) return Battle_RollScaledAiActionScore(a, s->f26);
    if (f & 0x80) return -Battle_RollScaledAiActionScore(a, s->f26);
    return func_02045748(s->f24) != 0;
}
