#include "ability_data.h"
extern s32 UnitType_TestJobLabelCompatibility(s32 unitDataGroupId, s32 templateId, s32 unitType, s32 jobLabelId, s32 *out);
extern s32 AbilityEntry_TestUnitCompatibility(s32 unit, s32 unitDataGroupId, s32 templateId, s32 unitType, s32 entryIndex, s32 *outInDefaultGroup);
s32 Unit_ResolveAbilityProgressIndex(s32 unit, s32 unitDataGroupId, s32 templateId, s32 abilityId, s32 s0, s32 unitType, u32 *outLearningLimit, s32 *s3) {
    SPAbilityEntry *progressRecord;
    AbilityDataRecord *abilityRecord;
    AbilityEntryData *abilityEntry;
    s32 v;
    if (abilityId == 0) return -1;
    if (outLearningLimit != 0) *outLearningLimit = 0;
    if (s3 != 0) *s3 = 0;
    if (abilityId >= 0x336 && abilityId <= 0x336 + 0x1c) {
        progressRecord = SystemData_GetRAbilityEntry(abilityId);
        if (outLearningLimit != 0) *outLearningLimit = progressRecord->learnLimit;
        if (unitDataGroupId != 0 && unitType != 0 && s0 != 0) {
            if (UnitType_TestJobLabelCompatibility(unitDataGroupId, templateId, unitType, s0 & 0xff, s3) == 0) return -1;
        }
        return progressRecord->progressIndex;
    }
    if (abilityId >= 0x353 && abilityId <= 0x353 + 0x27) {
        progressRecord = SystemData_GetPAbilityEntry(abilityId);
        if (outLearningLimit != 0) *outLearningLimit = progressRecord->learnLimit;
        if (unitDataGroupId != 0 && unitType != 0 && s0 != 0) {
            if (UnitType_TestJobLabelCompatibility(unitDataGroupId, templateId, unitType, s0 & 0xff, s3) == 0) return -1;
        }
        return progressRecord->progressIndex;
    }
    if (abilityId >= 1 && abilityId <= 0x335) {
        if (unitDataGroupId == 0) return 0x334 - 0x335;
        abilityRecord = AbilityData_GetRecord(abilityId);
        abilityEntry = AbilityEntry_GetData(s0);
        v = AbilityEntry_TestUnitCompatibility(unit, unitDataGroupId, templateId, unitType, s0, s3);
        if (abilityRecord->flags.bits.flag22) {
            if (!abilityRecord->flags.bits.unk_23) return -2;
        }
        {
            AbilityDataRecord *t = abilityRecord;
            if (t->learning[0].unk_00 != 0 && unitDataGroupId == t->learning[0].unk_00) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry->learnLimit;
                if (v != 0) return t->learning[0].unk_01;
            }
            if (t->learning[1].unk_00 != 0 && unitDataGroupId == t->learning[1].unk_00) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry->learnLimit;
                if (v != 0) return t->learning[1].unk_01;
            }
            if (t->learning[2].unk_00 != 0 && unitDataGroupId == t->learning[2].unk_00) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry->learnLimit;
                if (v != 0) return t->learning[2].unk_01;
            }
            if (t->learning[3].unk_00 != 0 && unitDataGroupId == t->learning[3].unk_00) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry->learnLimit;
                if (v != 0) return t->learning[3].unk_01;
            }
            if (t->learning[4].unk_00 != 0 && unitDataGroupId == t->learning[4].unk_00) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry->learnLimit;
                if (v != 0) return t->learning[4].unk_01;
            }
            if (t->learning[5].unk_00 != 0 && unitDataGroupId == t->learning[5].unk_00) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry->learnLimit;
                if (v != 0) return t->learning[5].unk_01;
            }
        }
    }
    return -1;
}
