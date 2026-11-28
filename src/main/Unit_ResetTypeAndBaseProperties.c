#include "types.h"

typedef struct {
    u8 p0[6];
    u8 unitType;
    u8 p7[7];
    u8 primaryAbilityGroupId;
    u8 pf;
    u16 labelMessageId;
    u16 helpContentKey;
    u8 p14[9];
    u8 f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
} UnitTypeResetRecordPrefixView;

extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_HasResettableType(void *);
extern void Unit_ClearPrimaryAbilityLearning(void *, s32);
extern s32 Unit_GetDataProperty(void *, s32);
extern void BattleSlot_UpdateDerivedProperties(void);

static inline BOOL zero6(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

UnitTypeResetRecordPrefixView *Unit_ResetTypeAndBaseProperties(UnitTypeResetRecordPrefixView *unit)
{
    if (zero6(unit)) return 0;
    if (Unit_HasResettableType(unit) == 0) return 0;
    Unit_ClearPrimaryAbilityLearning(unit, 1);
    unit->unitType = 0x34;
    unit->labelMessageId = Unit_GetDataProperty(unit, 0x4d);
    unit->helpContentKey = Unit_GetDataProperty(unit, 0x4e);
    unit->primaryAbilityGroupId = Unit_GetDataProperty(unit, 0x7a);
    unit->f1d = 1;
    unit->f1e = Unit_GetDataProperty(unit, 0x6d);
    unit->f1f = Unit_GetDataProperty(unit, 0x6e);
    unit->f20 = Unit_GetDataProperty(unit, 0x6f);
    unit->f21 = Unit_GetDataProperty(unit, 0x70);
    unit->f22 = Unit_GetDataProperty(unit, 0x71);
    unit->f23 = Unit_GetDataProperty(unit, 0x72);
    unit->f24 = Unit_GetDataProperty(unit, 0x73);
    unit->f25 = Unit_GetDataProperty(unit, 0x74);
    if (Unit_GetProperty(unit, 1) != 0) BattleSlot_UpdateDerivedProperties();
    return unit;
}
