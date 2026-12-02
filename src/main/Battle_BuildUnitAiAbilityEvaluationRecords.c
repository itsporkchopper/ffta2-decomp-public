#include "battle_action.h"

extern void *Unit_GetNthWeapon(void *, s32);
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Unit_BuildUsableAbilityRows(s32, void *, void *);
extern s32 Unit_BuildUsableItemAbilityRows(s32, void *, void *);
extern s32 Battle_BuildAiAbilityEvaluationRecords(UnitAiAbilityRecord *, s32, void *, void *, void *, s32, u16 *, s32, s32);

s32 Battle_BuildUnitAiAbilityEvaluationRecords(void *actingUnit, UnitAiAbilityRecord *evaluationRecordsOut, s32 maxRecordCount, s32 applyRestrictedAbilityFilter, s32 addSearchNodeValueLimit, u16 *evaluationFlagsOut)
{
    u8 abilityRows[0x400];
    s32 recordCount = 0;
    s32 rangeOffset;
    void *weaponId;
    s32 abilityRowCount;
    *evaluationFlagsOut = 0;
    weaponId = Unit_GetNthWeapon(actingUnit, 0);
    rangeOffset = 0;
    if (addSearchNodeValueLimit != 0) {
        rangeOffset = (u16)Unit_GetBattleSlotProperty(actingUnit, 0x34);
    }
    abilityRowCount = Unit_BuildUsableAbilityRows(0x80, abilityRows, actingUnit);
    recordCount += Battle_BuildAiAbilityEvaluationRecords(evaluationRecordsOut, maxRecordCount, actingUnit, weaponId, abilityRows, abilityRowCount, evaluationFlagsOut, applyRestrictedAbilityFilter, rangeOffset);
    if (*evaluationFlagsOut & 0x80) {
        abilityRowCount = Unit_BuildUsableItemAbilityRows(0x80, abilityRows, actingUnit);
        recordCount += Battle_BuildAiAbilityEvaluationRecords(&evaluationRecordsOut[recordCount], maxRecordCount - recordCount, actingUnit, weaponId, abilityRows, abilityRowCount, evaluationFlagsOut, applyRestrictedAbilityFilter, rangeOffset);
    }
    return recordCount;
}
