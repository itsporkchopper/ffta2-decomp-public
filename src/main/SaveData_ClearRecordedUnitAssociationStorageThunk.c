#include "types.h"
extern u32 SaveData_ClearRecordedUnitAssociationStorage(u32 a);
u32 SaveData_ClearRecordedUnitAssociationStorageThunk(u32 a)
{
    return SaveData_ClearRecordedUnitAssociationStorage(a);
}
