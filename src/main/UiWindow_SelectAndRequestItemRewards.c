#include "item_data.h"
typedef struct { u8 pad[0x85]; u8 rewardCount; u16 rewardItemIds[3]; } UiItemRewardListView;
extern const u16 gUiWindowItemRewardSelectionThresholds[];
extern const u16 gUiWindowItemRewardCounterVariableIds[];
extern u32 EventScript_GetSavedEventState(void);
extern u32 MenuWidget_GetItemRewardCount(void);
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern void SaveData_SetByteVariable(u32 variableIndex, u8 value);
extern u32 Rand_NextU32(u32 a);
extern void Inventory_AdjustQuantity(u32 itemId, u32 quantityDelta);
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void UiWindow_SelectAndRequestItemRewards(UiItemRewardListView *listWindow)
{
    u32 i;
    u32 selectionRecordCount;
    u32 counterVariableIndex;
    u32 selectionIndex;
    ItemRewardSelectionRecord *rewardSelection;
    u32 itemRewardCount;
    u16 itemId;
    i = 0;
    goto c1;
b1:
    if (EventScript_GetSavedEventState() <= gUiWindowItemRewardSelectionThresholds[i]) goto e1;
    i++;
c1:
    if (i < 4) goto b1;
e1:
    selectionRecordCount = ((i + 1) * 10) & 0xff;
    itemRewardCount = MenuWidget_GetItemRewardCount();
    listWindow->rewardCount = itemRewardCount;
    if ((itemRewardCount & 0xff) > 3) listWindow->rewardCount = 3;
    i = 0;
    goto c2;
b2:
    counterVariableIndex = gUiWindowItemRewardCounterVariableIds[i];
    selectionIndex = SaveData_GetByteVariable(counterVariableIndex);
    if ((s32)selectionIndex >= (s32)selectionRecordCount) {
        selectionIndex = (Rand_NextU32(0) >> 16) % selectionRecordCount;
    } else {
        SaveData_SetByteVariable(counterVariableIndex, selectionIndex + 1);
    }
    rewardSelection = MenuWidget_GetItemRewardSelectionRecord(selectionIndex);
    switch (i) {
    case 0: itemId = rewardSelection->itemIds[0]; break;
    case 1: itemId = rewardSelection->itemIds[1]; break;
    default: itemId = rewardSelection->itemIds[2]; break;
    }
    listWindow->rewardItemIds[i] = itemId;
    Inventory_AdjustQuantity(itemId, 1);
    i++;
c2:
    if ((s32)i < (s32)listWindow->rewardCount) goto b2;
}
