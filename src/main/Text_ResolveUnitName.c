#include "save_data.h"

extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern s32 UnitTemplate_GetNameString(s32);
extern u32 UnitType_GetNameString(u32 unitType);

s32 Text_ResolveUnitName(void)
{
    SaveSceneLoadParameters *nameRecord = SaveData_GetSceneLoadParameters();
    if (nameRecord->unitTemplateIndex != 0) {
        return UnitTemplate_GetNameString(nameRecord->unitTemplateIndex);
    }
    if (nameRecord->unitTypeIndex == 0) {
        return 0;
    }
    return UnitType_GetNameString(nameRecord->unitTypeIndex);
}
