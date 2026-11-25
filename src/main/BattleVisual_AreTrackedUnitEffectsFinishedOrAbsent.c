#include "types.h"

typedef struct TrackedUnitEffectNodeAccess { struct TrackedUnitEffectNodeAccess *next; u8 pad[0xc]; u32 effectHandle; } TrackedUnitEffectNodeAccess;
typedef struct { void *f0; TrackedUnitEffectNodeAccess *trackedEffects; } TrackedUnitEffectsAccess;

extern s32 func_0207d16c(u32 a);

s32 BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(TrackedUnitEffectsAccess *visualState)
{
    TrackedUnitEffectNodeAccess *effectNode = visualState->trackedEffects;
    goto cond;
body:
    if (func_0207d16c(effectNode->effectHandle) == 0) return 0;
    effectNode = effectNode->next;
cond:
    if (effectNode != 0) goto body;
    return 1;
}
