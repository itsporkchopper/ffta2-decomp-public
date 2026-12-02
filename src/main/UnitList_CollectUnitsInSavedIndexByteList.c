#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
static inline BOOL z(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
s32 UnitList_CollectUnitsInSavedIndexByteList(u32 *unitsOut, s32 maxUnits) {
    BattleSlot *battleSlot;
    u32 unit;
    s32 unitCount;
    s32 i;
    u8 *savedIndexByteList;
    s32 k;
    s32 found;
    u32 battleSlotNumber;
    savedIndexByteList = SaveData_GetSecondaryBlockThunk()->savedUnitIndexBytes;
    battleSlot = BattleSlot_GetArray();
    unitCount = 0;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 0x20)) goto next;
    if (!has(unit, 0x100)) goto next;
    battleSlotNumber = Unit_GetProperty(unit, 2) & 0xff;
    found = 0;
    k = 0;
    goto kc;
kb:
    if (savedIndexByteList[k] != 0) {
        if (battleSlotNumber == savedIndexByteList[k] - 1) {
            found = 1;
            goto kd;
        }
    }
    k++;
kc:
    if (k < 8) goto kb;
kd:
    if (found == 0) goto next;
    if (unitsOut != 0) unitsOut[unitCount] = unit;
    unitCount++;
    if (unitCount > maxUnits) {
        unitCount = maxUnits;
        goto end;
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
end:
    return unitCount;
}
