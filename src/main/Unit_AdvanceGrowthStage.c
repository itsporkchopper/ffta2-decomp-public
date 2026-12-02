#include "unit.h"

extern s32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern s32 Unit_CalculateGrowthProperty(Unit *unit, s32 propertyId, s32 initialDataPropertyId, s32 growthDataPropertyId, s32 minimumValue, s32 maximumValue);

static inline BOOL z6(Unit *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t1(Unit *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(Unit *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
static inline BOOL t20(Unit *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }

s32 Unit_AdvanceGrowthStage(Unit *unit)
{
    s32 nextGrowthStage;
    s32 useReducedPrimaryResourceCap, unitFlagsBits0And2Clear;

    if (z6(unit)) {
        return 0;
    }
    nextGrowthStage = Unit_GetProperty(unit, 0xe) + 1;
    if (nextGrowthStage > 99) {
        unit->level = 99;
        return 0;
    }
    useReducedPrimaryResourceCap = 0;
    unitFlagsBits0And2Clear = 0;
    unit->level = nextGrowthStage;
    if (!t1(unit)) {
        if (!t4(unit)) {
            unitFlagsBits0And2Clear = 1;
        }
    }
    if (unitFlagsBits0And2Clear != 0) {
        if (!t20(unit)) {
            useReducedPrimaryResourceCap = 1;
        }
    }
    unit->maximumPrimaryResource = Unit_CalculateGrowthProperty(unit, 0x1e, 0x5f, 0x60, 0, useReducedPrimaryResourceCap != 0 ? 999 : 9999);
    unit->maximumSecondaryResource = Unit_CalculateGrowthProperty(unit, 0x20, 0x61, 0x62, 0, 999);
    unit->currentPrimaryResource = unit->maximumPrimaryResource;
    unit->currentSecondaryResource = 0;
    unit->attack = Unit_CalculateGrowthProperty(unit, 0x21, 0x65, 0x66, 1, 999);
    unit->defense = Unit_CalculateGrowthProperty(unit, 0x22, 0x67, 0x68, 1, 999);
    unit->magick = Unit_CalculateGrowthProperty(unit, 0x23, 0x69, 0x6a, 1, 999);
    unit->resistance = Unit_CalculateGrowthProperty(unit, 0x24, 0x6b, 0x6c, 1, 999);
    unit->readinessIncrement = Unit_CalculateGrowthProperty(unit, 0x11, 0x63, 0x64, 0x32, 0x95);
    return 1;
}
