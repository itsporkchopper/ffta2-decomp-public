#include "save_data.h"
#pragma opt_propagation off

extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void Battle_RemoveUnitPointer(Unit *unit);
extern void Unit_ClearBattleRelations(Unit *unit);
extern void Unit_ClearAdjacentTileFlagCodes(Unit *unit);
extern void BattleSlot_ClearRecord(void *battleSlot);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 EventScript_GetSceneCheckResult(void);
extern void Unit_ClearRecord(Unit *unit);

static inline BOOL nzb(u32 v)
{
    return v != 0;
}

static inline BOOL tm(void *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void Unit_RemoveFromBattle(Unit *unit)
{
    void *battleSlot;
    u32 savedBattleSlotNumber;
    u32 requiredUnitFlagsSet;
    u32 r6;
    u32 r7;

    if (unit == 0) return;
    battleSlot = (void *)Unit_GetProperty(unit, 1);
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState) {
        Battle_RemoveUnitPointer(unit);
        return;
    }
    Unit_ClearBattleRelations(unit);
    requiredUnitFlagsSet = 0;
    if (tm(unit, 0x20)) {
        if (tm(unit, 0x1000)) requiredUnitFlagsSet = 1;
    }
    if (requiredUnitFlagsSet) Unit_ClearAdjacentTileFlagCodes(unit);
    if (battleSlot != 0) {
        BattleSlot_ClearRecord(battleSlot);
        unit->battleSlot = 0;
    }
    savedBattleSlotNumber = unit->battleSlotNumber;
    r6 = 0;
    unit->battleSlotNumber = 0;
    unit->assignedSelector = 0;
    unit->flags &= ~0x508;
    r7 = r6;
    if (!tm(unit, 1)) {
        if (!tm(unit, 4)) r7 = 1;
    }
    if (r7) {
        if (!tm(unit, 0x20)) r6 = 1;
    }
    if (r6) {
        if (!tm(unit, 0x10)) {
            if (EventScript_GetSceneCheckResult() == 2) unit->flags &= ~0x800;
            if (tm(unit, 0x800)) {
                r7 = r6 = 1;
                if (!Unit_TestFlagSafe(unit, 1)) {
                    if (!Unit_TestFlagSafe(unit, 9)) r7 = 0;
                }
                if (!r7) {
                    if (!Unit_TestFlagSafe(unit, 0xb)) r6 = 0;
                }
                if (nzb(r6)) unit->currentPrimaryResource = 1;
                unit->battleSlotNumber = savedBattleSlotNumber;
            } else {
                unit->currentPrimaryResource = unit->maximumPrimaryResource;
                unit->currentSecondaryResource = 0;
            }
            MI_CpuFill8(unit->flagBits, 0, 12);
        }
    }
    Battle_RemoveUnitPointer(unit);
    if (tm(unit, 0x10) || tm(unit, 0x40)) Unit_ClearRecord(unit);
}
