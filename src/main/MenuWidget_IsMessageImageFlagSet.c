#include "types.h"
extern s32 SaveData_GetFlag(u32);
BOOL MenuWidget_IsMessageImageFlagSet(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return SaveData_GetFlag((u16)(x + 0x204)) != 0;
}
