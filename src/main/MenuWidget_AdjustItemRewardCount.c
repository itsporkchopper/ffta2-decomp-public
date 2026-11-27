#include "types.h"
extern s32 SaveData_GetByteVariable(s32);
extern void SaveData_SetByteVariable(s32, u32);
void MenuWidget_AdjustItemRewardCount(s32 d)
{
    s32 v = SaveData_GetByteVariable(0xe);
    v += d;
    if (v < 0) {
        v = 0;
    } else if (v > 3) {
        v = 3;
    }
    SaveData_SetByteVariable(0xe, v & 0xff);
}
