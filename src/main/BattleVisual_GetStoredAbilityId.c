#include "types.h"

typedef struct { u8 pad0[0x1c]; u32 f1c; } S;

u16 BattleVisual_GetStoredAbilityId(S *s)
{
    return s->f1c;
}
