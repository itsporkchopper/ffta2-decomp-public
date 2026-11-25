#include "types.h"

typedef struct { u8 pad0[0x1c]; u32 f1c; u8 pad1[0x2c - 0x20]; u16 h2c; u8 pad2[0x36 - 0x2e]; u16 h36; } S;

u16 BattleVisual_GetEffectiveAbilityId(S *s)
{
    if (s->h2c & 0x10) return s->h36;
    return s->f1c;
}
