#include "types.h"

typedef struct { u32 pad[10]; u32 f28_0 : 1; u32 f28_1 : 1; } UnitStepDelayAccess;
typedef struct { u8 pad[0x20]; u16 itemId; } UnitStepItemAccess;
typedef struct { UnitStepItemAccess *unitStepState; u8 *unitSlots; s32 unitCount; u32 task; } UnitActionStepsAccess;
typedef struct { u32 f0; u32 f4; UnitActionStepsAccess *steps; void (*cb)(u32); } UnitActionStepsTaskAccess;
extern void BattleVisual_PresentUnitActionStep(UnitStepItemAccess *visualState, u32 unitSlotIndex, u32 nextUnitSlot, u32 startIndex);
extern s32 ItemData_IsTypeNineteenOrTwenty(u32 itemId);

void BattleVisual_RunUnitActionStepsTask(UnitActionStepsTaskAccess *task)
{
    s32 i = 0;
    UnitActionStepsAccess *steps = task->steps;
    u32 noUnitSlot = 0;
    goto cond;
    body:
    {
        s32 j = i + 1;
        u32 nextUnitSlot;
        if (j >= steps->unitCount) nextUnitSlot = noUnitSlot; else nextUnitSlot = steps->unitSlots[j];
        BattleVisual_PresentUnitActionStep(steps->unitStepState, steps->unitSlots[i], nextUnitSlot, i);
        j = i + 1;
        if (j >= steps->unitCount) goto end;
        if (ItemData_IsTypeNineteenOrTwenty(steps->unitStepState->itemId) != 0 && ((UnitStepDelayAccess *)steps->unitStepState)->f28_1) {
            task->cb(0x22);
        } else {
            task->cb(7);
        }
        i++;
    }
    cond:
    if (i < steps->unitCount) goto body;
    end:
    steps->task = 0;
}
