#include "types.h"
extern void SaveData_ClearRecordedUnitAssociationStorageThunk(void);
s32 ScriptBuiltin_ClearSavedSelectorAssociations(void)
{
    SaveData_ClearRecordedUnitAssociationStorageThunk();
    return 2;
}
