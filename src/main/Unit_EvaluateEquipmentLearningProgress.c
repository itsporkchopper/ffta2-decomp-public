#include "unit.h"
typedef struct { u8 pad[6]; u8 f6; u8 pad2[5]; } ItemAbilityRowView;
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern s32 ItemAbility_BuildLearningRows(Unit *unit, u32 itemId, u32 clearRowCount, ItemAbilityRowView *learningRowsOut);
extern BOOL ItemAbility_EvaluateProgressIncrement(ItemAbilityRowView *row, u32 progressIncrement, s32 testOnly);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
#pragma opt_strength_reduction off
u32 Unit_EvaluateEquipmentLearningProgress(Unit *unit, s32 progressIncrement, s32 testOnly) {
    ItemAbilityRowView learningRows[3];
    s32 i;
    u32 itemId;
    u32 completionResult;
    s32 j;
    s32 rowCount;
    completionResult = 0;
    if (z(unit) || progressIncrement < 0) return 0;
    i = 0;
    goto ci;
bi:
    itemId = unit->equippedItemIds[i];
    if (itemId == 0) goto ni;
    rowCount = ItemAbility_BuildLearningRows(unit, itemId, 3, learningRows);
    j = 0;
    goto cj;
bj:
    if (*(u8 *)((u8 *)learningRows + 6 + j * 12) != 0) {
        completionResult |= ItemAbility_EvaluateProgressIncrement((ItemAbilityRowView *)((u8 *)learningRows + j * 12), progressIncrement, testOnly);
        if (completionResult != 0 && testOnly != 0) return completionResult;
    }
    j++;
cj:
    if (j < rowCount) goto bj;
ni:
    i++;
ci:
    if (i < 5) goto bi;
    if (completionResult != 0 && testOnly == 0) unit->flags |= 0x2000;
    return completionResult;
}
