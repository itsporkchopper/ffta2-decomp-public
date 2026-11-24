#include "types.h"
extern s32 SaveData_GetFlag(u32 v);
BOOL func_020f513c(u32 id)
{
    if (id >= 0x200) return 0;
    return SaveData_GetFlag((u16)(id + 0x2e0)) != 0;
}
