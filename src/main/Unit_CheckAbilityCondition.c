#include "save_data.h"

extern s32 Unit_IsOnTileWithFlags(void *w, u32 v);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern s32 Battle_CountUnitsByDataGroup(u32 unitDataGroupId, s32 applyAdditionalFlagFilter);

s32 Unit_CheckAbilityCondition(void *unit, s32 conditionCode, s32 flag, s32 z)
{
    u32 val = 0;
    s32 type = 0;
    s32 result;
    u32 unitType;

    if (conditionCode == 0) {
        return 1;
    }
    switch (conditionCode) {
    case 1: type = 1; val = 2; break;
    case 2: type = 1; val = 0x10000; break;
    case 3: type = 1; val = 0x20000; break;
    case 4: type = 1; val = 0x40000; break;
    case 5: type = 1; val = 0x80000; break;
    case 6: type = 2; break;
    case 7: type = 2; val = 1; break;
    case 8: type = 2; val = 2; break;
    case 9: type = 2; val = 3; break;
    case 10: type = 3; val = 0x34; break;
    case 11: type = 4; val = 0x38; break;
    case 12: type = 4; val = 0x48; break;
    default:
        if (conditionCode > 12) {
            val = conditionCode - 12;
            type = 5;
        }
        break;
    }
    result = 1;
    switch (type) {
    case 1:
        if (flag == 0) return 1;
        if (z != 0) return 1;
        result = Unit_IsOnTileWithFlags(unit, val);
        break;
    case 2:
        {
            SaveSceneLoadParameters *sceneLoadParameters = SaveData_GetSceneLoadParameters();
            if (flag == 0) return 1;
            result = (val == sceneLoadParameters->mapEffectResourceId);
        }
        break;
    case 3:
        unitType = Unit_GetProperty(unit, 6) & 0xff;
        result = (unitType == 0x9d);
        if (result == 0) result = (unitType == 0x9e);
        if (result == 0) result = (unitType == 0x9f);
        if (result == 0) result = (unitType == 0xa0);
        if (result == 0) result = (unitType == 0xa1);
        if (result == 0) result = (unitType == 0xa2);
        break;
    case 4:
        if (flag == 0) return 1;
        result = Unit_TestFlagSafe(unit, val);
        break;
    case 5:
        if (flag == 0) return 1;
        result = (u32)Battle_CountUnitsByDataGroup((u8)(s8)val, 1) >= 1;
        break;
    }
    return result;
}
