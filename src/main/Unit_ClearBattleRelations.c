#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern s32 Unit_ClearReciprocalFlagRelation(s32 unit);
extern void Unit_SetSecondBattleRelationPartner(s32 unit, s32 partnerUnit);
extern void Unit_SetFlag(s32 unit, s32 flagIndex, s32 flagValue);
extern void Unit_SetFirstBattleRelationPartner(s32 unit, s32 partnerUnit);
extern s32 BattleSlot_GetProperty(BattleSlot *battleSlot, s32 propertyId);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Unit_GetSecondBattleRelationPartner(s32 unit);
extern s32 Unit_GetFirstBattleRelationPartner(s32 unit);

static inline s32 isz(s32 unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline s32 chk(s32 unit, s32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

#pragma opt_lifetimes off

s32 Unit_ClearBattleRelations(s32 unit)
{
    s32 reciprocalPartner;
    s32 i;
    s32 slotUnit;
    BattleSlot *battleSlot;
    s32 flag;

    battleSlot = BattleSlot_GetArray();
    reciprocalPartner = Unit_ClearReciprocalFlagRelation(unit);
    Unit_SetSecondBattleRelationPartner(unit, 0);
    Unit_SetFlag(unit, 0x3b, 0);
    Unit_SetFirstBattleRelationPartner(unit, 0);
    Unit_SetFlag(unit, 0x35, 0);
    i = 0;
    goto cond;
body:
    slotUnit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (slotUnit == 0) goto next;
    if (isz(slotUnit)) goto next;
    if (chk(slotUnit, 0x20)) goto next;
    flag = 0;
    if (chk(slotUnit, 0x20)) {
        if (chk(slotUnit, 0x1000)) flag = 1;
    }
    if (flag != 0) goto next;
    flag = Unit_GetSecondBattleRelationPartner(slotUnit);
    if (flag == unit) {
        Unit_SetSecondBattleRelationPartner(slotUnit, 0);
        Unit_SetFlag(slotUnit, 0x3b, 0);
    }
    flag = Unit_GetFirstBattleRelationPartner(slotUnit);
    if (flag == unit) {
        Unit_SetFirstBattleRelationPartner(slotUnit, 0);
        Unit_SetFlag(slotUnit, 0x35, 0);
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    return reciprocalPartner;
}
