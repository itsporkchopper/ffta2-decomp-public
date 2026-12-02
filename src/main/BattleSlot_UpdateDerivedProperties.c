#include "battle_slot.h"

typedef struct UnitRecord UnitRecord;

extern u32 Unit_GetProperty(UnitRecord *unit, u32 propertyId);
extern UnitRecord *BattleSlot_GetProperty(void *battleSlot, u32 propertyId);
extern s32 Unit_TestFlagSafe(UnitRecord *unit, u32 flagIndex);
extern u16 Unit_CalculateDerivedProperty(UnitRecord *unit, u16 *equipmentOverride, s32 kind);
extern u32 SaveData_GetByteVariable(u32 variableIndex);

static inline BOOL z6(UnitRecord *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL tm(UnitRecord *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void BattleSlot_UpdateDerivedProperties(BattleSlot *battleSlot)
{
    UnitRecord *unit;
    u32 stepHeightLimit;
    u32 baseMovementCostLimit;
    u32 movementCostLimit;
    u32 movementCostLimitBonusEligible;
    u32 unitFlagsBits0And2And5Clear;
    u32 unitFlagsBits0And2Clear;

    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z6(unit)) return;
    if (tm(unit, 0x40)) return;
    battleSlot->derivedMovementMode = Unit_CalculateDerivedProperty(unit, 0, 0x5b);
    if (Unit_TestFlagSafe(unit, 0xb) != 0) battleSlot->derivedMovementMode = 1;
    battleSlot->derivedProperty49 = Unit_CalculateDerivedProperty(unit, 0, 0x5c);
    stepHeightLimit = (u8)Unit_CalculateDerivedProperty(unit, 0, 0x5e);
    baseMovementCostLimit = (u8)Unit_CalculateDerivedProperty(unit, 0, 0x5d);
    movementCostLimit = baseMovementCostLimit;
    if (Unit_TestFlagSafe(unit, 0x37) != 0) {
        stepHeightLimit = (u8)(stepHeightLimit + 1);
        movementCostLimit = (u8)(movementCostLimit + 1);
    }
    unitFlagsBits0And2And5Clear = 0;
    movementCostLimitBonusEligible = 1;
    unitFlagsBits0And2Clear = 0;
    if (!tm(unit, 1)) {
        if (!tm(unit, 4)) unitFlagsBits0And2Clear = 1;
    }
    if (unitFlagsBits0And2Clear) {
        if (!tm(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
    }
    if (unitFlagsBits0And2And5Clear == 0) {
        if (Unit_GetProperty(unit, 4) != 2) movementCostLimitBonusEligible = 0;
    }
    if (movementCostLimitBonusEligible) {
        if (SaveData_GetByteVariable(0x171) == 0x15) {
            movementCostLimit = (u8)(movementCostLimit + 1);
        } else if (SaveData_GetByteVariable(0x171) == 0x16) {
            movementCostLimit = (u8)(movementCostLimit + 2);
        }
    }
    battleSlot->derivedStepHeightLimit = stepHeightLimit;
    battleSlot->derivedStepHeightLimitPlusOne = stepHeightLimit + 1;
    battleSlot->derivedMovementCostLimit = movementCostLimit;
    battleSlot->derivedReadinessIncrement = Unit_CalculateDerivedProperty(unit, 0, 0x11);
}
