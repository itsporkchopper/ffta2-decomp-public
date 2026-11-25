#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 effectHandle; } TrackedUnitEffectNodeAccess;
typedef struct { void *f0; TrackedUnitEffectNodeAccess *trackedEffects; } TrackedUnitEffectsAccess;

extern void func_0207d114(TrackedUnitEffectsAccess *l, TrackedUnitEffectNodeAccess *n);

void BattleVisual_ClearTrackedUnitEffects(TrackedUnitEffectsAccess *visualState)
{
    TrackedUnitEffectNodeAccess *effectNode = visualState->trackedEffects;
    goto cond;
body:
    func_0207d114(visualState, visualState->trackedEffects);
    effectNode = visualState->trackedEffects;
cond:
    if (effectNode != 0) goto body;
}
