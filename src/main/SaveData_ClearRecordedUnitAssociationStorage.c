#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SaveData_ClearRecordedUnitAssociationStorage(void)
{
    MI_CpuFill8(SaveData_GetSecondaryBlockThunk()->recordedUnitAssociations, 0, 0x14);
}
