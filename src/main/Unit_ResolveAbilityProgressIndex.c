#include "types.h"
typedef struct { u8 pad[0x20]; u32 f20_0 : 22; u32 b22 : 1; u32 b23 : 1; u32 rest : 8; } AbilityRecordView;
extern u8 *SystemData_GetRAbilityEntry(s32 id);
extern u8 *SystemData_GetPAbilityEntry(s32 id);
extern AbilityRecordView *AbilityData_GetRecord(s32 id);
extern u8 *AbilityEntry_GetData(s32 id);
extern s32 UnitType_TestJobLabelCompatibility(s32 a, s32 b, s32 c, s32 d, s32 *out);
extern s32 AbilityEntry_TestUnitCompatibility(s32 a, s32 b, s32 c, s32 d, s32 e, s32 *f);
s32 Unit_ResolveAbilityProgressIndex(s32 unit, s32 unitDataGroupId, s32 templateId, s32 abilityId, s32 s0, s32 unitType, u32 *outLearningLimit, s32 *s3) {
    u8 *progressRecord;
    AbilityRecordView *abilityRecord;
    u8 *abilityEntry;
    s32 v;
    if (abilityId == 0) return -1;
    if (outLearningLimit != 0) *outLearningLimit = 0;
    if (s3 != 0) *s3 = 0;
    if (abilityId >= 0x336 && abilityId <= 0x336 + 0x1c) {
        progressRecord = SystemData_GetRAbilityEntry(abilityId);
        if (outLearningLimit != 0) *outLearningLimit = progressRecord[0];
        if (unitDataGroupId != 0 && unitType != 0 && s0 != 0) {
            if (UnitType_TestJobLabelCompatibility(unitDataGroupId, templateId, unitType, s0 & 0xff, s3) == 0) return -1;
        }
        return progressRecord[1];
    }
    if (abilityId >= 0x353 && abilityId <= 0x353 + 0x27) {
        progressRecord = SystemData_GetPAbilityEntry(abilityId);
        if (outLearningLimit != 0) *outLearningLimit = progressRecord[0];
        if (unitDataGroupId != 0 && unitType != 0 && s0 != 0) {
            if (UnitType_TestJobLabelCompatibility(unitDataGroupId, templateId, unitType, s0 & 0xff, s3) == 0) return -1;
        }
        return progressRecord[1];
    }
    if (abilityId >= 1 && abilityId <= 0x335) {
        if (unitDataGroupId == 0) return 0x334 - 0x335;
        abilityRecord = AbilityData_GetRecord(abilityId);
        abilityEntry = AbilityEntry_GetData(s0);
        v = AbilityEntry_TestUnitCompatibility(unit, unitDataGroupId, templateId, unitType, s0, s3);
        if (abilityRecord->b22) {
            if (!abilityRecord->b23) return -2;
        }
        {
            u8 *t = (u8 *)abilityRecord;
            if (t[0x24] != 0 && unitDataGroupId == t[0x24]) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry[9];
                if (v != 0) return t[0x25];
            }
            if (t[0x26] != 0 && unitDataGroupId == t[0x26]) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry[9];
                if (v != 0) return t[0x27];
            }
            if (t[0x28] != 0 && unitDataGroupId == t[0x28]) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry[9];
                if (v != 0) return t[0x29];
            }
            if (t[0x2a] != 0 && unitDataGroupId == t[0x2a]) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry[9];
                if (v != 0) return t[0x2b];
            }
            if (t[0x2c] != 0 && unitDataGroupId == t[0x2c]) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry[9];
                if (v != 0) return t[0x2d];
            }
            if (t[0x2e] != 0 && unitDataGroupId == t[0x2e]) {
                if (outLearningLimit != 0) *outLearningLimit = abilityEntry[9];
                if (v != 0) return t[0x2f];
            }
        }
    }
    return -1;
}
