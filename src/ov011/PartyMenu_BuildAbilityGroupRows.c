#include "ability_data.h"
#include "ui_object.h"
#include "ui_list.h"

typedef struct {
    u32 labelText;
    u16 learningProgressSum;
    u16 learningLimitSum;
    u32 abilityGroupId : 16;
    u32 progressPercent : 8;
    u32 learningComplete : 1;
    u32 f25 : 1;
    u32 f26 : 1;
    u32 f27 : 1;
    u32 rest : 4;
} PartyMenuAbilityGroupRowAccess;

typedef struct { u8 bit0 : 1; } AbilityGroupRaceBits;


typedef struct {
    UiObj base;
    UiList *listChild;
    u8 *p80;
    u8 *context;
    u8 hitRects[0x1fe - 0x88];
    s16 rowCapacity;
    u8 pad200[8];
    u32 selectionGroupId;
    u8 pad20c[8];
    s32 initialRowIndex;
    PartyMenuAbilityGroupRowAccess *rows;
    u32 windowFlags;
} PartyMenuAbilityGroupWindowAccess;

extern void *PartyMenu_GetSelectedEntry(PartyMenuAbilityGroupWindowAccess *);
extern s32 PartyMenu_EnsureAndClearWindowStorage(PartyMenuAbilityGroupWindowAccess *, s32);
extern void PartyMenu_ShowListMessagePanel(PartyMenuAbilityGroupWindowAccess *, s32);
extern void PartyMenu_ShowAbilityListMessagePanel(PartyMenuAbilityGroupWindowAccess *);
extern void PartyMenu_SortAbilityGroupRows(PartyMenuAbilityGroupRowAccess *, s32);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_HasFixedLoadoutAbilityGroup(void *);
extern void *Msg_GetString(u16, s32, s32);
extern s32 Unit_SummarizeAbilityGroupLearning(void *, u8, u16 *);
extern void AbilityGroup_CopyUnitMask(void *, void *);
extern s32 BitArray_Test(void *, s32);
extern void UiList_ConfigureGrid(UiList *, s16, s32, s32);
extern void UiList_SetScrollAndSelection(UiList *, s32, s32, s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowAbilityCategory(u32);
extern void ItemInfo_SetAbilityCategory(u32);
extern u8 *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, void *, s32);
extern s32 UiTextPanel_GetMinimumGroupY(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(UiList *, void *, s32, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 PartyMenu_BuildAbilityGroupRows(PartyMenuAbilityGroupWindowAccess *self) {
    PartyMenuAbilityGroupRowAccess *row;
    AbilityGroupData *groupRecord;
    s32 i;
    s32 rowCount;
    s32 fixedPrefixCount;
    s32 primaryGroupId;
    void *unit;
    s32 includeExtraGroup;
    u32 unitMaskIndex;
    u32 selectedGroupId;
    u16 learningTotals[2];
    u8 unitMask[8];
    s32 markedAbilityCount;

    unit = PartyMenu_GetSelectedEntry(self);
    rowCount = 0;
    fixedPrefixCount = 0;
    {
        s16 rowCapacity = 0x20;
        s16 rowStride = 0xc;
        self->rowCapacity = rowCapacity;
        PartyMenu_EnsureAndClearWindowStorage(self, rowCapacity * rowStride);
    }
    PartyMenu_ShowListMessagePanel(self, 1);
    PartyMenu_ShowAbilityListMessagePanel(self);
    *(u16 *)(self->context + 0x600) = 5;
    row = self->rows;
    unitMaskIndex = (u8)Unit_GetProperty(unit, 5);
    primaryGroupId = (u8)Unit_GetProperty(unit, 0xa);
    includeExtraGroup = Unit_HasFixedLoadoutAbilityGroup(unit);

    row[0].abilityGroupId = 0;
    row[0].labelText = (u32)Msg_GetString(0x23d8, 0, 0);
    row[0].f26 = 0;
    row[0].learningComplete = 0;
    row[0].f25 = 0;
    row[1].abilityGroupId = primaryGroupId;
    row[1].labelText = (u32)Msg_GetString(row[1].abilityGroupId + 0x7d0, 0, 0);
    row[1].f25 = 0;
    row[1].f26 = 1;
    row[1].f27 = 1;
    Unit_SummarizeAbilityGroupLearning(unit, (u8)row[1].abilityGroupId, learningTotals);
    {
        u16 limitSum = learningTotals[1];
        row[1].learningProgressSum = learningTotals[0];
        row[1].learningLimitSum = limitSum;
    }
    if (row[1].learningProgressSum == row[1].learningLimitSum) {
        row[1].learningComplete = 1;
    }
    row[1].progressPercent = row[1].learningProgressSum * 100 / row[1].learningLimitSum;
    row += 2;
    rowCount = (u8)(rowCount + 2);
    fixedPrefixCount = (u8)(fixedPrefixCount + 2);
    if (includeExtraGroup != 0) {
        row->abilityGroupId = 0x56;
        row->labelText = (u32)Msg_GetString(row->abilityGroupId + 0x7d0, 0, 0);
        row->f26 = 0;
        row->f25 = 0;
        row->f27 = 1;
        Unit_SummarizeAbilityGroupLearning(unit, (u8)row->abilityGroupId, learningTotals);
        {
            u16 limitSum = learningTotals[1];
            row->learningProgressSum = learningTotals[0];
            row->learningLimitSum = limitSum;
        }
        if (row->learningProgressSum == row->learningLimitSum) {
            row->learningComplete = 1;
        }
        row->progressPercent = row->learningProgressSum * 100 / row->learningLimitSum;
        row++;
        rowCount = (u8)(rowCount + 1);
        fixedPrefixCount = (u8)(fixedPrefixCount + 1);
    }
    i = 1;
    goto cond;
body:
    {
        if (rowCount >= self->rowCapacity - fixedPrefixCount) {
            goto done;
        }
        if (i == 0x58 || i == primaryGroupId) {
            goto next;
        }
        if (i == 0x56 && includeExtraGroup != 0) {
            goto next;
        }
        groupRecord = AbilityGroup_GetData(i);
        AbilityGroup_CopyUnitMask(groupRecord->groupMaskBytes, unitMask);
        if (BitArray_Test(unitMask, unitMaskIndex) == 0 && !((AbilityGroupRaceBits *)groupRecord->groupMaskBytes)->bit0) {
            goto next;
        }
        markedAbilityCount = Unit_SummarizeAbilityGroupLearning(unit, (u8)i, learningTotals);
        if (i != primaryGroupId) {
            if (!((AbilityGroupRaceBits *)groupRecord->groupMaskBytes)->bit0 && markedAbilityCount == 0) {
                goto next;
            }
        }
        row->abilityGroupId = i;
        row->labelText = (u32)Msg_GetString(row->abilityGroupId + 0x7d0, 0, 0);
        {
            u16 progressSum = learningTotals[0];
            u16 limitSum = learningTotals[1];
            row->learningProgressSum = progressSum;
            row->learningLimitSum = limitSum;
        }
        row->f26 = 1;
        if (i == 0x56) {
            row->f26 = 0;
        }
        if (i != primaryGroupId) {
            row->f25 = 1;
        }
        if (row->learningProgressSum == row->learningLimitSum) {
            row->learningComplete = 1;
        }
        row->progressPercent = row->learningProgressSum * 100 / row->learningLimitSum;
        row++;
        rowCount = (u8)(rowCount + 1);
    next:
        i++;
    }
cond:
    if (i < 0x60) goto body;
done:
    PartyMenu_SortAbilityGroupRows(self->rows + fixedPrefixCount, rowCount - fixedPrefixCount);
    UiList_ConfigureGrid(self->listChild, self->listChild->columnCount, rowCount, 0);
    self->initialRowIndex = 0;
    row = self->rows;
    if ((u8)Unit_GetProperty(unit, 0xb) != 0) {
        row->f25 = 1;
    }
    i = 0;
    goto cond2;
body2:
    if (row->abilityGroupId == self->selectionGroupId) {
        self->initialRowIndex = i;
        goto done2;
    }
    i++;
    row++;
cond2:
    if (i < rowCount) goto body2;
done2:
    UiList_SetScrollAndSelection(self->listChild, 0, self->initialRowIndex, 0);
    if (self->initialRowIndex == 0) {
        UiTextPanel_SetNormalBrightnessById(0x24, 0);
    }
    {
        UiList *listChild = self->listChild;
        s32 idx;
        row = self->rows;
        if (listChild == 0) {
            idx = 0;
        } else {
            idx = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
        }
        selectedGroupId = (u16)(u16)row[idx].abilityGroupId;
    }
    {
        s32 detailView = ItemInfo_GetDetailView();
        if (detailView != 4) {
            ItemInfo_ShowAbilityCategory(selectedGroupId);
        } else if (detailView == 4) {
            ItemInfo_SetAbilityCategory(selectedGroupId);
        }
    }
    {
        u8 *labelElement = UiElement_FindById(&self->base.elementStorage, 0x10);
        UiText_SetString(labelElement, Msg_GetString((u8)Unit_GetProperty(unit, 0xb) + 0x7d0, 0, 0), 0);
    }
    {
        u16 windowHeight = self->base.heightBits;
        s16 y = UiTextPanel_GetMinimumGroupY(0) - windowHeight - 1;
        UiObj_SetRect(self, self->base.x, y, self->base.widthBits, windowHeight);
    }
    UiList_RebuildHitRects(self->listChild, self->hitRects, 0xffff, 0);
    self->windowFlags |= 0x200000;
    return 0;
}
