#include "types.h"
#pragma opt_strength_reduction off

typedef struct { void *p; u32 b; u32 c; } E;
typedef struct { s32 n; E e[1]; } L;

extern s32 Efx_IsHandleReadyOrAbsent(void *handle);

s32 BattleVisual_AreEffectHandlesReadyOrAbsent(L *itemEffectResources)
{
    s32 i = 0;
    goto cond;
body:
    if (Efx_IsHandleReadyOrAbsent(itemEffectResources->e[i].p) == 0) return 0;
    i++;
cond:
    if (i < ((volatile L *)itemEffectResources)->n) goto body;
    return 1;
}
