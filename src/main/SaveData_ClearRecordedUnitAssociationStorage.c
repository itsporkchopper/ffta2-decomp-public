#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SaveData_ClearRecordedUnitAssociationStorage(void)
{
    MI_CpuFill8(SaveData_GetSecondaryBlockThunk() + 0x1ec + 0x1400, 0, 0x14);
}
