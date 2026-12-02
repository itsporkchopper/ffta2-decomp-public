#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off

typedef struct {
    u16 abilityId;
    u16 entryIndex;
    u8 costOrItemCount : 8;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 pad5 : 3;
    u8 pad6[2];
} AbilityListRowView;

typedef struct {
    u32 a;
    u32 b;
} W;

extern u32 Unit_GetProperty(void *unit, s32 k);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern s32 Unit_UsesAlternateAbilityCostResource(void *w);
extern u32 BattleSlot_GetProperty(u32 battleSlot, s32 k);

u32 Unit_FilterUsableAbilityRows(s32 rowCount, AbilityListRowView *inputRows, AbilityListRowView *outputRows, void *unit, u16 resourceBudget, void *unused)
{
    u32 battleSlot;
    s32 b;
    s32 usesAlternateCostResource;
    u32 i;
    u32 outputRowCount;
    battleSlot = Unit_GetProperty(unit, 1);
    b = Unit_TestFlagSafe(unit, 0x1c);
    usesAlternateCostResource = 0;
    outputRowCount = 0;

    if (Unit_UsesAlternateAbilityCostResource(unit) != 0) {
        resourceBudget = Unit_GetProperty(unit, 0x1d);
        usesAlternateCostResource = 1;
    }
    i = 0;
    goto cond;
body:
    if (usesAlternateCostResource != 0) {
        if (inputRows->f4) goto next;
        if (inputRows->f0 && resourceBudget <= inputRows->costOrItemCount) goto next;
    } else {
        if (inputRows->f4) goto next;
        if (inputRows->f0 && resourceBudget < inputRows->costOrItemCount) goto next;
    }
    if (!inputRows->f1 && b != 0) goto next;
    if (inputRows->f3) {
        if (BattleSlot_GetProperty(battleSlot, 0x38) & (1 << (inputRows->abilityId - 0x289))) goto next;
    }
    *(W *)&outputRows[outputRowCount] = *(W *)inputRows;
    outputRowCount = (u16)(outputRowCount + 1);
next:
    i = (u16)(i + 1);
    inputRows++;
cond:
    if ((s32)i < rowCount) goto body;
    return outputRowCount;
}
