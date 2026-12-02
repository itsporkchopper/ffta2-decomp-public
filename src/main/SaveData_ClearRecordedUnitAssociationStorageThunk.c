#include "types.h"
extern void SaveData_ClearRecordedUnitAssociationStorage(void);
void SaveData_ClearRecordedUnitAssociationStorageThunk(void)
{
    SaveData_ClearRecordedUnitAssociationStorage();
}
