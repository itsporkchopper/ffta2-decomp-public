#include "types.h"
extern s32 SaveData_GetFlag(u32);
BOOL func_020f5ff8(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return SaveData_GetFlag((u16)(x + 0x204)) != 0;
}
