#include "types.h"

typedef struct {
    u32 textPointer;
    u16 unitTypeId;
    u16 h6;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u32 learningPercent : 8;
    u32 learningComplete : 1;
    s32 selectionEnabled : 1;
    u32 isCurrentUnitType : 1;
    u32 learningProgressEnabled : 1;
    u32 currentTypeLearningRequirementsMet : 1;
    u32 equipmentCheckFailed : 1;
    s32 nameHiddenBySaveFlag : 1;
    u32 f15 : 1;
    u32 f16 : 1;
    u32 resetTypeOption : 1;
    u32 rest : 14;
} PartyMenuUnitTypeRowAccess;

typedef struct {
    u8 pad0[6];
    u8 unitTypeId;
} PartyMenuUnitTypeAccess;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
} PartyMenuUnitTypeListAccess;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuUnitTypeListAccess *listChild;
    u8 pad80[0x1fe - 0x80];
    s16 rowClearCount;
    u8 pad200[0x214 - 0x200];
    s32 selectionIndex;
    PartyMenuUnitTypeRowAccess *rows;
} PartyMenuUnitTypeWindowAccess;

typedef struct {
    u16 prerequisiteSaveFlagIndex;
    u8 b2;
    u8 unitTypeId;
    u8 firstAllowedTemplateId;
    u8 secondAllowedTemplateId;
    u8 firstAbilityGroupId;
    u8 firstGroupCountThreshold;
    u8 secondAbilityGroupId;
    u8 secondGroupCountThreshold;
} PartyMenuUnitTypeChoiceMetadataAccess;

extern PartyMenuUnitTypeAccess *PartyMenu_GetSelectedEntry(PartyMenuUnitTypeWindowAccess *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetDataProperty(PartyMenuUnitTypeAccess *, s32);
extern void Unit_CalculateEquipmentStats(void *, PartyMenuUnitTypeAccess *, s32);
extern s32 Unit_GetProperty(PartyMenuUnitTypeAccess *, s32);
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 Unit_HasItemClassPermissionOverride(PartyMenuUnitTypeAccess *);
extern PartyMenuUnitTypeChoiceMetadataAccess *SystemData_GetUnitTypeRequirementRecord(s32);
extern s32 UnitData_GetProperty(s32, s32, s32);
extern void *Msg_GetString(u16, s32, s32);
extern s32 Unit_SummarizeAbilityGroupLearning(PartyMenuUnitTypeAccess *, u8, void *);
extern s32 PartyMenu_MeetsCurrentUnitTypeLearningRequirements(PartyMenuUnitTypeAccess *);
extern s32 SaveData_GetFlag(void);
extern s32 Unit_CheckEquipmentForTemplateAndType(s32, s32, s32, s32, void *, s32, s32);
extern s32 Unit_CalculateDerivedProperty(PartyMenuUnitTypeAccess *, s32, s32);
extern s32 Unit_HasResettableType(PartyMenuUnitTypeAccess *);
extern void PartyMenu_SortUnitTypeRows(PartyMenuUnitTypeWindowAccess *, s32);
extern void UiList_ConfigureGrid(PartyMenuUnitTypeListAccess *, s16, s32, s32);
extern void UiList_SetScrollAndSelection(PartyMenuUnitTypeListAccess *, s32, s32, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
s32 PartyMenu_BuildUnitTypeRows(PartyMenuUnitTypeWindowAccess *window) {
    PartyMenuUnitTypeRowAccess *row;
    PartyMenuUnitTypeAccess *unit;
    PartyMenuUnitTypeChoiceMetadataAccess *choiceMetadata;
    s32 i;
    s32 unitTemplateId;
    s32 rowCount;
    u8 originalUnitTypeId;
    s32 a;
    s32 classPermissionOverride;
    s16 baselineEquipmentStats[9];
    u8 equipmentBytes[10];
    u16 learningTotals[2];
    u32 equippedPAbilityId;

    row = window->rows;
    unit = PartyMenu_GetSelectedEntry(window);
    rowCount = 0;
    MI_CpuFill8(row, 0, window->rowClearCount << 4);
    if (Unit_GetDataProperty(unit, 0x8a) != 0) {
        Unit_CalculateEquipmentStats((u8 *)baselineEquipmentStats, unit, rowCount);
        a = (u8)Unit_GetProperty(unit, 5);
        unitTemplateId = (u8)Unit_GetProperty(unit, 4);
        originalUnitTypeId = (u8)Unit_GetProperty(unit, 6);
        equippedPAbilityId = (u16)Unit_GetProperty(unit, 0x29);
        MI_CpuCopy8(Unit_GetProperty(unit, 0x25), equipmentBytes, 10);
        classPermissionOverride = Unit_HasItemClassPermissionOverride(unit);
        i = 0;
        goto cond;
    body:
        choiceMetadata = SystemData_GetUnitTypeRequirementRecord(i);
        if (a != UnitData_GetProperty(0, choiceMetadata->unitTypeId, 0x5a)) {
            goto next;
        }
        if (choiceMetadata->firstAllowedTemplateId == 0 && choiceMetadata->secondAllowedTemplateId == 0) {
        } else {
            if (unitTemplateId != choiceMetadata->firstAllowedTemplateId && unitTemplateId != choiceMetadata->secondAllowedTemplateId) {
                goto next;
            }
            if (unitTemplateId == 0) {
                goto next;
            }
        }
        row->unitTypeId = choiceMetadata->unitTypeId;
        row->textPointer = (u32)Msg_GetString(row->unitTypeId + 0x3e8, 0, 0);
        row->selectionEnabled = 1;
        row->currentTypeLearningRequirementsMet = 1;
        row->h6 = i + 0xcb2f;
        row->nameHiddenBySaveFlag = 0;
        row->isCurrentUnitType = 0;
        if (originalUnitTypeId == choiceMetadata->unitTypeId) {
            row->selectionEnabled = 0;
            row->isCurrentUnitType = 1;
        }
        if (choiceMetadata->firstAbilityGroupId != 0 && choiceMetadata->firstGroupCountThreshold != 0) {
            if (Unit_SummarizeAbilityGroupLearning(unit, choiceMetadata->firstAbilityGroupId, 0) < choiceMetadata->firstGroupCountThreshold) {
                row->selectionEnabled = 0;
            }
        }
        if (choiceMetadata->secondAbilityGroupId != 0 && choiceMetadata->secondGroupCountThreshold != 0) {
            if (Unit_SummarizeAbilityGroupLearning(unit, choiceMetadata->secondAbilityGroupId, 0) < choiceMetadata->secondGroupCountThreshold) {
                row->selectionEnabled = 0;
            }
        }
        if (i == 0x34) {
            if (unitTemplateId == 4) {
                row->selectionEnabled = 0;
                row->f15 = 1;
            } else if (unitTemplateId == 8) {
                row->selectionEnabled = 0;
                row->f16 = 1;
            }
        }
        if (choiceMetadata->prerequisiteSaveFlagIndex != 0) {
            if (SaveData_GetFlag() == 0) {
                row->textPointer = (u32)Msg_GetString(0x23c2, 0, 0);
                row->selectionEnabled = 0;
                row->nameHiddenBySaveFlag = 1;
            }
        }
        if (row->selectionEnabled) {
            row->currentTypeLearningRequirementsMet = PartyMenu_MeetsCurrentUnitTypeLearningRequirements(unit);
            row->equipmentCheckFailed = Unit_CheckEquipmentForTemplateAndType(unitTemplateId, choiceMetadata->unitTypeId, classPermissionOverride, equippedPAbilityId, equipmentBytes, 0, -1) != 0;
        }
        if (!row->nameHiddenBySaveFlag) {
            unit->unitTypeId = choiceMetadata->unitTypeId;
            row->b8 = Unit_CalculateDerivedProperty(unit, 0, 0x5d) - baselineEquipmentStats[4];
            row->b9 = Unit_CalculateDerivedProperty(unit, 0, 0x5e) - baselineEquipmentStats[5];
            row->ba = Unit_CalculateDerivedProperty(unit, 0, 0x75) - baselineEquipmentStats[6];
            unit->unitTypeId = originalUnitTypeId;
        }
        Unit_SummarizeAbilityGroupLearning(unit, (u8)UnitData_GetProperty(0, choiceMetadata->unitTypeId, 0x7a), learningTotals);
        if (learningTotals[0] == learningTotals[1]) {
            row->learningComplete = 1;
        }
        row->learningProgressEnabled = 1;
        row->learningPercent = learningTotals[0] * 100 / learningTotals[1];
        rowCount = (u8)(rowCount + 1);
        row++;
    next:
        i++;
    cond:
        if (i < 0x42) goto body;
    } else {
        if (Unit_HasResettableType(unit) != 0) {
            Unit_CalculateEquipmentStats((u8 *)baselineEquipmentStats, unit, rowCount);
            originalUnitTypeId = (u8)Unit_GetProperty(unit, 6);
            row->unitTypeId = originalUnitTypeId;
            row->textPointer = (u32)Msg_GetString(row->unitTypeId + 0x3e8, 0, 0);
            row->selectionEnabled = 0;
            row->isCurrentUnitType = 1;
            row->h6 = 0xcb91;
            row->learningProgressEnabled = 1;
            Unit_SummarizeAbilityGroupLearning(unit, (u8)UnitData_GetProperty(0, (u8)row->unitTypeId, 0x7a), learningTotals);
            if (learningTotals[0] == learningTotals[1]) {
                row->learningComplete = 1;
            }
            row->learningPercent = learningTotals[0] * 100 / learningTotals[1];
            row++;
            {
                s32 fallbackUnitTypeId = 0x34;
                row->unitTypeId = fallbackUnitTypeId;
                row->textPointer = (u32)Msg_GetString(fallbackUnitTypeId + 0x3e8, 0, 0);
            }
            row->selectionEnabled = 1;
            row->isCurrentUnitType = 0;
            row->h6 = 0xcb91;
            row->learningProgressEnabled = 1;
            row->resetTypeOption = 1;
            unit->unitTypeId = 0x34;
            row->b8 = Unit_CalculateDerivedProperty(unit, 0, 0x5d) - baselineEquipmentStats[4];
            row->b9 = Unit_CalculateDerivedProperty(unit, 0, 0x5e) - baselineEquipmentStats[5];
            row->ba = Unit_CalculateDerivedProperty(unit, 0, 0x75) - baselineEquipmentStats[6];
            rowCount = 2;
            unit->unitTypeId = originalUnitTypeId;
        }
        if (Unit_GetProperty(unit, 4) == 7) {
            row->unitTypeId = Unit_GetProperty(unit, 6);
            row->textPointer = (u32)Msg_GetString(row->unitTypeId + 0x3e8, 0, 0);
            row->selectionEnabled = 0;
            row->isCurrentUnitType = 1;
            row->h6 = 0xcb91;
            row->learningProgressEnabled = 1;
            Unit_SummarizeAbilityGroupLearning(unit, (u8)UnitData_GetProperty(0, (u8)row->unitTypeId, 0x7a), learningTotals);
            if (learningTotals[0] == learningTotals[1]) {
                row->learningComplete = 1;
            }
            row->learningPercent = learningTotals[0] * 100 / learningTotals[1];
            rowCount = 1;
        }
    }
    PartyMenu_SortUnitTypeRows(window, rowCount);
    UiList_ConfigureGrid(window->listChild, window->listChild->columnCount, rowCount, 0);
    window->selectionIndex = 0;
    originalUnitTypeId = (u8)Unit_GetProperty(unit, 6);
    row = window->rows;
    i = 0;
    goto cond2;
body2:
    if (row->unitTypeId == originalUnitTypeId) {
        window->selectionIndex = i;
        goto done2;
    }
    i++;
    row++;
cond2:
    if (i < rowCount) goto body2;
done2:
    UiList_SetScrollAndSelection(window->listChild, 0, window->selectionIndex, 1);
    return 0;
}
