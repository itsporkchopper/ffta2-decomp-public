#include "types.h"

typedef struct TrackedUnitEffectNodeAccess { struct TrackedUnitEffectNodeAccess *next; u8 pad[0xc]; u32 effectHandle; } TrackedUnitEffectNodeAccess;
typedef struct { void *f0; TrackedUnitEffectNodeAccess *trackedEffects; } TrackedUnitEffectsAccess;

extern s32 BattleVisual_IsTrackedUnitEffectFinishedOrAbsent(u32 effectHandle);
extern void BattleVisual_ReleaseTrackedUnitEffectNode(TrackedUnitEffectsAccess *visualState, TrackedUnitEffectNodeAccess *n);
extern TrackedUnitEffectNodeAccess *Mem_AllocHeap5Tail(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Unit_GetProperty(u32 unit, u32 k);
extern u32 EfxCommon_CreateSingleTargetInstanceModeTwo(u32 a);
extern TrackedUnitEffectNodeAccess *List_Append(TrackedUnitEffectNodeAccess *head, TrackedUnitEffectNodeAccess *n);

void BattleVisual_CreateTrackedUnitEffect(TrackedUnitEffectsAccess *visualState, u32 unit)
{
    TrackedUnitEffectNodeAccess *effectNode = visualState->trackedEffects;
    TrackedUnitEffectNodeAccess *nextEffectNode;
    TrackedUnitEffectNodeAccess *newEffectNode;
    goto cond;
body:
    nextEffectNode = effectNode->next;
    if (BattleVisual_IsTrackedUnitEffectFinishedOrAbsent(effectNode->effectHandle) != 0) BattleVisual_ReleaseTrackedUnitEffectNode(visualState, effectNode);
    effectNode = nextEffectNode;
cond:
    if (effectNode != 0) goto body;
    newEffectNode = Mem_AllocHeap5Tail(0x14);
    MI_CpuFill8(newEffectNode, 0, 0x14);
    newEffectNode->effectHandle = EfxCommon_CreateSingleTargetInstanceModeTwo((u8)Unit_GetProperty(unit, 2));
    visualState->trackedEffects = List_Append(visualState->trackedEffects, newEffectNode);
}
