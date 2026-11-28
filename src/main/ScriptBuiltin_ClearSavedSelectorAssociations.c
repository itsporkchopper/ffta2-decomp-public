#include "types.h"
extern void SaveData_ClearRecordedUnitAssociationStorageThunk(void);
s32 ScriptBuiltin_ClearSavedSelectorAssociations(void *vmContext, u32 functionId)
{
    SaveData_ClearRecordedUnitAssociationStorageThunk();
    return 2;
}
