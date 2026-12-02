#include "item_data.h"

ItemRewardSelectionRecord *MenuWidget_GetItemRewardSelectionRecord(s32 idx)
{
    ItemRewardSelectionRecord *rewardSelections = SystemData_GetTable(SYSTEM_DATA_ITEM_REWARD_SELECTION);
    if (rewardSelections == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 49) {
        idx = 49;
    }
    return &rewardSelections[idx];
}
