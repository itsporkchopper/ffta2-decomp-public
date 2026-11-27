#include "types.h"
extern s32 SaveData_GetByteVariable(s32);
s32 MenuWidget_GetItemRewardCount(void)
{
    return SaveData_GetByteVariable(0xe);
}
