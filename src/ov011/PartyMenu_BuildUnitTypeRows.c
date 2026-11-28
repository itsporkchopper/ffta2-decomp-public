#include "types.h"

typedef struct {
    u32 textPointer;
    u16 unitTypeId;
    u16 h6;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u32 pct : 8;
    u32 f8 : 1;
    s32 f9 : 1;
    u32 f10 : 1;
    u32 f11 : 1;
    u32 f12 : 1;
    u32 f13 : 1;
    s32 f14 : 1;
    u32 f15 : 1;
    u32 f16 : 1;
    u32 f17 : 1;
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
    u16 h0;
    u8 b2;
    u8 unitTypeId;
    u8 b4;
    u8 b5;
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
s32 PartyMenu_BuildUnitTypeRows(PartyMenuUnitTypeWindowAccess *self) {
    PartyMenuUnitTypeRowAccess *row;
    PartyMenuUnitTypeAccess *unit;
    PartyMenuUnitTypeChoiceMetadataAccess *choiceMetadata;
    s32 i;
    s32 b;
    s32 cnt;
    u8 originalUnitTypeId;
    s32 a;
    s32 p14;
    s16 buf[9];
    u8 equipmentBytes[10];
    u16 learningTotals[2];
    u32 p10;

    row = self->rows;
    unit = PartyMenu_GetSelectedEntry(self);
    cnt = 0;
    MI_CpuFill8(row, 0, self->rowClearCount << 4);
    if (Unit_GetDataProperty(unit, 0x8a) != 0) {
        Unit_CalculateEquipmentStats((u8 *)buf, unit, cnt);
        a = (u8)Unit_GetProperty(unit, 5);
        b = (u8)Unit_GetProperty(unit, 4);
        originalUnitTypeId = (u8)Unit_GetProperty(unit, 6);
        p10 = (u16)Unit_GetProperty(unit, 0x29);
        MI_CpuCopy8(Unit_GetProperty(unit, 0x25), equipmentBytes, 10);
        p14 = Unit_HasItemClassPermissionOverride(unit);
        i = 0;
        goto cond;
    body:
        choiceMetadata = SystemData_GetUnitTypeRequirementRecord(i);
        if (a != UnitData_GetProperty(0, choiceMetadata->unitTypeId, 0x5a)) {
            goto next;
        }
        if (choiceMetadata->b4 == 0 && choiceMetadata->b5 == 0) {
        } else {
            if (b != choiceMetadata->b4 && b != choiceMetadata->b5) {
                goto next;
            }
            if (b == 0) {
                goto next;
            }
        }
        row->unitTypeId = choiceMetadata->unitTypeId;
        row->textPointer = (u32)Msg_GetString(row->unitTypeId + 0x3e8, 0, 0);
        row->f9 = 1;
        row->f12 = 1;
        row->h6 = i + 0xcb2f;
        row->f14 = 0;
        row->f10 = 0;
        if (originalUnitTypeId == choiceMetadata->unitTypeId) {
            row->f9 = 0;
            row->f10 = 1;
        }
        if (choiceMetadata->firstAbilityGroupId != 0 && choiceMetadata->firstGroupCountThreshold != 0) {
            if (Unit_SummarizeAbilityGroupLearning(unit, choiceMetadata->firstAbilityGroupId, 0) < choiceMetadata->firstGroupCountThreshold) {
                row->f9 = 0;
            }
        }
        if (choiceMetadata->secondAbilityGroupId != 0 && choiceMetadata->secondGroupCountThreshold != 0) {
            if (Unit_SummarizeAbilityGroupLearning(unit, choiceMetadata->secondAbilityGroupId, 0) < choiceMetadata->secondGroupCountThreshold) {
                row->f9 = 0;
            }
        }
        if (i == 0x34) {
            if (b == 4) {
                row->f9 = 0;
                row->f15 = 1;
            } else if (b == 8) {
                row->f9 = 0;
                row->f16 = 1;
            }
        }
        if (choiceMetadata->h0 != 0) {
            if (SaveData_GetFlag() == 0) {
                row->textPointer = (u32)Msg_GetString(0x23c2, 0, 0);
                row->f9 = 0;
                row->f14 = 1;
            }
        }
        if (row->f9) {
            row->f12 = PartyMenu_MeetsCurrentUnitTypeLearningRequirements(unit);
            row->f13 = Unit_CheckEquipmentForTemplateAndType(b, choiceMetadata->unitTypeId, p14, p10, equipmentBytes, 0, -1) != 0;
        }
        if (!row->f14) {
            unit->unitTypeId = choiceMetadata->unitTypeId;
            row->b8 = Unit_CalculateDerivedProperty(unit, 0, 0x5d) - buf[4];
            row->b9 = Unit_CalculateDerivedProperty(unit, 0, 0x5e) - buf[5];
            row->ba = Unit_CalculateDerivedProperty(unit, 0, 0x75) - buf[6];
            unit->unitTypeId = originalUnitTypeId;
        }
        Unit_SummarizeAbilityGroupLearning(unit, (u8)UnitData_GetProperty(0, choiceMetadata->unitTypeId, 0x7a), learningTotals);
        if (learningTotals[0] == learningTotals[1]) {
            row->f8 = 1;
        }
        row->f11 = 1;
        row->pct = learningTotals[0] * 100 / learningTotals[1];
        cnt = (u8)(cnt + 1);
        row++;
    next:
        i++;
    cond:
        if (i < 0x42) goto body;
    } else {
        if (Unit_HasResettableType(unit) != 0) {
            Unit_CalculateEquipmentStats((u8 *)buf, unit, cnt);
            originalUnitTypeId = (u8)Unit_GetProperty(unit, 6);
            row->unitTypeId = originalUnitTypeId;
            row->textPointer = (u32)Msg_GetString(row->unitTypeId + 0x3e8, 0, 0);
            row->f9 = 0;
            row->f10 = 1;
            row->h6 = 0xcb91;
            row->f11 = 1;
            Unit_SummarizeAbilityGroupLearning(unit, (u8)UnitData_GetProperty(0, (u8)row->unitTypeId, 0x7a), learningTotals);
            if (learningTotals[0] == learningTotals[1]) {
                row->f8 = 1;
            }
            row->pct = learningTotals[0] * 100 / learningTotals[1];
            row++;
            {
                s32 fallbackUnitTypeId = 0x34;
                row->unitTypeId = fallbackUnitTypeId;
                row->textPointer = (u32)Msg_GetString(fallbackUnitTypeId + 0x3e8, 0, 0);
            }
            row->f9 = 1;
            row->f10 = 0;
            row->h6 = 0xcb91;
            row->f11 = 1;
            row->f17 = 1;
            unit->unitTypeId = 0x34;
            row->b8 = Unit_CalculateDerivedProperty(unit, 0, 0x5d) - buf[4];
            row->b9 = Unit_CalculateDerivedProperty(unit, 0, 0x5e) - buf[5];
            row->ba = Unit_CalculateDerivedProperty(unit, 0, 0x75) - buf[6];
            cnt = 2;
            unit->unitTypeId = originalUnitTypeId;
        }
        if (Unit_GetProperty(unit, 4) == 7) {
            row->unitTypeId = Unit_GetProperty(unit, 6);
            row->textPointer = (u32)Msg_GetString(row->unitTypeId + 0x3e8, 0, 0);
            row->f9 = 0;
            row->f10 = 1;
            row->h6 = 0xcb91;
            row->f11 = 1;
            Unit_SummarizeAbilityGroupLearning(unit, (u8)UnitData_GetProperty(0, (u8)row->unitTypeId, 0x7a), learningTotals);
            if (learningTotals[0] == learningTotals[1]) {
                row->f8 = 1;
            }
            row->pct = learningTotals[0] * 100 / learningTotals[1];
            cnt = 1;
        }
    }
    PartyMenu_SortUnitTypeRows(self, cnt);
    UiList_ConfigureGrid(self->listChild, self->listChild->columnCount, cnt, 0);
    self->selectionIndex = 0;
    originalUnitTypeId = (u8)Unit_GetProperty(unit, 6);
    row = self->rows;
    i = 0;
    goto cond2;
body2:
    if (row->unitTypeId == originalUnitTypeId) {
        self->selectionIndex = i;
        goto done2;
    }
    i++;
    row++;
cond2:
    if (i < cnt) goto body2;
done2:
    UiList_SetScrollAndSelection(self->listChild, 0, self->selectionIndex, 1);
    return 0;
}
