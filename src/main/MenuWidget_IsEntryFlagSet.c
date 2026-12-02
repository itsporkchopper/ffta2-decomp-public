#include "types.h"
extern s32 SaveData_GetFlag(u32 flagIndex);
BOOL MenuWidget_IsEntryFlagSet(u32 entryId)
{
    if (entryId >= 0x200) return 0;
    return SaveData_GetFlag((u16)(entryId + 0x2e0)) != 0;
}
