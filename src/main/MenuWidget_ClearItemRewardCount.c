#include "types.h"
extern void SaveData_SetByteVariable(s32, u32);
void MenuWidget_ClearItemRewardCount(void)
{
    SaveData_SetByteVariable(0xe, 0);
}
