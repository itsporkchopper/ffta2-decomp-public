#include "types.h"

typedef struct { u8 pad[0xc]; u8 templateIndex; u8 unitTypeIndex; } UnitNameSelectorAccess;
extern UnitNameSelectorAccess *SaveData_GetSceneLoadParameters(void);
extern s32 UnitTemplate_GetNameString(s32);
extern s32 UnitType_GetNameString(void);

s32 Text_ResolveUnitName(void)
{
    UnitNameSelectorAccess *nameRecord = SaveData_GetSceneLoadParameters();
    if (nameRecord->templateIndex != 0) {
        return UnitTemplate_GetNameString(nameRecord->templateIndex);
    }
    if (nameRecord->unitTypeIndex == 0) {
        return 0;
    }
    return UnitType_GetNameString();
}
