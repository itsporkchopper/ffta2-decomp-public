#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
typedef struct { u8 pad[0xa]; u16 animationId; u8 pad2[0x2c]; } UnitVisualStepAccess;
typedef struct { u8 pad[0x1a]; u8 stepCount : 4; u8 hi : 4; u8 animationFacing : 4; u8 hi2 : 4; u8 pad2[0x44]; UnitVisualStepAccess steps[1]; } UnitVisualLinkAccess;
extern void MI_CpuFill8(void *, s32, s32);
extern void *Battle_GetUnitBySlotIndex(void *);
extern s32 Battle_GetContext(void);
extern void BattleVisual_ApplyUnitVisualStateRecord(s32, void *, s32, UnitVisualStepAccess *, s32, void *, s32, s32);
extern void BattleVisual_QueueUnitValueIndicators(void *, UnitVisualStepAccess *, s32);
extern void UnitActor_QueueAnimationByUnit(void *, s32, s32, s32, s32);
static inline BOOL lt(UnitVisualStepAccess *e) { return e->animationId < 0xff; }
s32 BattleVisual_ApplyUnitVisualStateSequence(UnitVisualLinkAccess *unitLink, void *unitSlotIndex)
{
    u8 stateChangeFlags[8];
    UnitVisualStepAccess *step;
    void *unit;
    s32 i;
    MI_CpuFill8(stateChangeFlags, 0, 8);
    unit = Battle_GetUnitBySlotIndex(unitSlotIndex);
    i = 0;
    goto cond;
body:
    step = &unitLink->steps[i];
    BattleVisual_ApplyUnitVisualStateRecord(Battle_GetContext(), unit, 0, step, 0, stateChangeFlags, 0, 0xff);
    BattleVisual_QueueUnitValueIndicators(unit, step, 0);
    i++;
cond:
    if (i < unitLink->stepCount) goto body;
    if (lt(step)) {
        UnitActor_QueueAnimationByUnit(unit, step->animationId, unitLink->animationFacing, 0, 0);
    }
    return -1;
}
