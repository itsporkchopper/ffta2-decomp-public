#include "types.h"
extern s32 SaveData_GetByteVariable(s32);
extern void SaveData_SetByteVariable(s32, u32);
void MenuWidget_AdjustItemRewardCount(s32 countDelta)
{
    s32 itemRewardCount = SaveData_GetByteVariable(0xe);
    itemRewardCount += countDelta;
    if (itemRewardCount < 0) {
        itemRewardCount = 0;
    } else if (itemRewardCount > 3) {
        itemRewardCount = 3;
    }
    SaveData_SetByteVariable(0xe, itemRewardCount & 0xff);
}
