#include "types.h"
extern s32 SaveData_GetFlag(u32);
extern void SaveData_SetFlag(u32, s32);
void MenuWidget_SetMessageImageFlag(u32 messageImageId)
{
    u32 flagIndex;
    if (messageImageId >= 0x80) {
        return;
    }
    flagIndex = (u16)(messageImageId + 0x204);
    if (SaveData_GetFlag(flagIndex) != 0) {
        return;
    }
    SaveData_SetFlag(flagIndex, 1);
}
