#include "types.h"
extern u8 *func_020bca7c(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SaveData_ClearRecordedUnitAssociationStorage(void)
{
    MI_CpuFill8(func_020bca7c() + 0x1ec + 0x1400, 0, 0x14);
}
