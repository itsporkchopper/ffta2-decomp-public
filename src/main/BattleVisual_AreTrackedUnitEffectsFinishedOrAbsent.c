#include "types.h"

typedef struct TrackedUnitEffectNodeAccess { struct TrackedUnitEffectNodeAccess *next; u8 pad[0xc]; u32 effectHandle; } TrackedUnitEffectNodeAccess;
typedef struct { void *f0; TrackedUnitEffectNodeAccess *trackedEffects; } TrackedUnitEffectsAccess;

extern s32 BattleVisual_IsTrackedUnitEffectFinishedOrAbsent(u32 effectHandle);

s32 BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(TrackedUnitEffectsAccess *visualState)
{
    TrackedUnitEffectNodeAccess *effectNode = visualState->trackedEffects;
    goto cond;
body:
    if (BattleVisual_IsTrackedUnitEffectFinishedOrAbsent(effectNode->effectHandle) == 0) return 0;
    effectNode = effectNode->next;
cond:
    if (effectNode != 0) goto body;
    return 1;
}
