#include "types.h"

typedef struct {
    u8 pad[5];
    u8 b5;
} P;

extern s32 Unit_IsOnTileWithFlags(void *w, u32 v);
extern P *SaveData_GetSceneLoadParameters(void *w);
extern u32 Unit_GetProperty(void *w, s32 id);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern u32 Battle_CountUnitsByDataGroup(u32 v);

s32 Unit_CheckAbilityCondition(void *unit, s32 conditionCode, s32 flag, s32 z)
{
    u32 val = 0;
    s32 type = 0;
    s32 r;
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
    r = 1;
    switch (type) {
    case 1:
        if (flag == 0) return 1;
        if (z != 0) return 1;
        r = Unit_IsOnTileWithFlags(unit, val);
        break;
    case 2:
        {
            P *p = SaveData_GetSceneLoadParameters(unit);
            if (flag == 0) return 1;
            r = (val == p->b5);
        }
        break;
    case 3:
        unitType = Unit_GetProperty(unit, 6) & 0xff;
        r = (unitType == 0x9d);
        if (r == 0) r = (unitType == 0x9e);
        if (r == 0) r = (unitType == 0x9f);
        if (r == 0) r = (unitType == 0xa0);
        if (r == 0) r = (unitType == 0xa1);
        if (r == 0) r = (unitType == 0xa2);
        break;
    case 4:
        if (flag == 0) return 1;
        r = Unit_TestFlagSafe(unit, val);
        break;
    case 5:
        if (flag == 0) return 1;
        r = Battle_CountUnitsByDataGroup((u8)(s8)val) >= 1;
        break;
    }
    return r;
}
