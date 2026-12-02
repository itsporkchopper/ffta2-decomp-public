#include "types.h"

extern void MI_CpuFill8(void *p, s32 a, s32 b);
u8 gSaveMenuBackupInitializationClearBase[0x40];

void SaveMenu_ClearBackupInitializationStoragePrefix(void)
{
    MI_CpuFill8(gSaveMenuBackupInitializationClearBase, 0, 0x40);
}
