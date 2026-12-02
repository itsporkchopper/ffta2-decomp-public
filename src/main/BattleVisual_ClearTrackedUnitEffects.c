#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 effectHandle; } TrackedUnitEffectNodeAccess;
typedef struct { void *f0; TrackedUnitEffectNodeAccess *trackedEffects; } TrackedUnitEffectsAccess;

extern void BattleVisual_ReleaseTrackedUnitEffectNode(TrackedUnitEffectsAccess *visualState, TrackedUnitEffectNodeAccess *n);

void BattleVisual_ClearTrackedUnitEffects(TrackedUnitEffectsAccess *visualState)
{
    TrackedUnitEffectNodeAccess *effectNode = visualState->trackedEffects;
    goto cond;
body:
    BattleVisual_ReleaseTrackedUnitEffectNode(visualState, visualState->trackedEffects);
    effectNode = visualState->trackedEffects;
cond:
    if (effectNode != 0) goto body;
}
