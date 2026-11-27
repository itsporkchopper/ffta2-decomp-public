#include "types.h"
extern s32 SaveData_GetFlag(u32 v);
BOOL MenuWidget_IsEntryFlagSet(u32 id)
{
    if (id >= 0x200) return 0;
    return SaveData_GetFlag((u16)(id + 0x2e0)) != 0;
}
