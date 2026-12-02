#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 effectHandle; } TrackedUnitEffectNodeAccess;
typedef struct { void *f0; TrackedUnitEffectNodeAccess *trackedEffects; } TrackedUnitEffectsAccess;

extern void EfxCommon_ReleaseHandle(u32 handle);
extern TrackedUnitEffectNodeAccess *List_Remove(TrackedUnitEffectNodeAccess *head, TrackedUnitEffectNodeAccess *n);
extern void Mem_Free(void *ptr);

void BattleVisual_ReleaseTrackedUnitEffectNode(TrackedUnitEffectsAccess *visualState, TrackedUnitEffectNodeAccess *effectNode)
{
    EfxCommon_ReleaseHandle(effectNode->effectHandle);
    visualState->trackedEffects = List_Remove(visualState->trackedEffects, effectNode);
    Mem_Free(effectNode);
}
