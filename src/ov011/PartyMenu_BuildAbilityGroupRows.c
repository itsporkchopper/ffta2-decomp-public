#include "types.h"

typedef struct {
    u32 labelText;
    u16 learningProgressSum;
    u16 learningLimitSum;
    u32 id : 16;
    u32 pct : 8;
    u32 f24 : 1;
    u32 f25 : 1;
    u32 f26 : 1;
    u32 f27 : 1;
    u32 rest : 4;
} PartyMenuAbilityGroupRowAccess;

typedef struct {
    u8 pad0[4];
    u8 fl4 : 1;
} PartyMenuAbilityGroupEligibilityAccess;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9f[0xa2 - 0xa0];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} PartyMenuAbilityGroupGridAccess;

typedef struct {
    u8 pad0[0x1c];
    s16 windowX;
    u16 pad1e;
    u16 windowWidth;
    u16 windowHeight;
    u8 x24[0x7c - 0x24];
    PartyMenuAbilityGroupGridAccess *listChild;
    u8 *p80;
    u8 *context;
    u8 x88[0x1fe - 0x88];
    s16 rowCapacity;
    u8 pad200[8];
    u32 selectionGroupId;
    u8 pad20c[8];
    s32 initialRowIndex;
    PartyMenuAbilityGroupRowAccess *rows;
    u32 w21c;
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
extern PartyMenuAbilityGroupEligibilityAccess *AbilityGroup_GetData(s32);
extern void AbilityGroup_CopyUnitMask(void *, void *);
extern s32 BitArray_Test(void *, s32);
extern void UiList_ConfigureGrid(PartyMenuAbilityGroupGridAccess *, s16, s32, s32);
extern void UiList_SetScrollAndSelection(PartyMenuAbilityGroupGridAccess *, s32, s32, s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowAbilityCategory(u32);
extern void ItemInfo_SetAbilityCategory(u32);
extern u8 *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, void *, s32);
extern s32 UiTextPanel_GetMinimumGroupY(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(PartyMenuAbilityGroupGridAccess *, void *, s32, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 PartyMenu_BuildAbilityGroupRows(PartyMenuAbilityGroupWindowAccess *self) {
    PartyMenuAbilityGroupRowAccess *row;
    PartyMenuAbilityGroupEligibilityAccess *groupRecord;
    s32 i;
    s32 cnt;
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
    cnt = 0;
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

    row[0].id = 0;
    row[0].labelText = (u32)Msg_GetString(0x23d8, 0, 0);
    row[0].f26 = 0;
    row[0].f24 = 0;
    row[0].f25 = 0;
    row[1].id = primaryGroupId;
    row[1].labelText = (u32)Msg_GetString(row[1].id + 0x7d0, 0, 0);
    row[1].f25 = 0;
    row[1].f26 = 1;
    row[1].f27 = 1;
    Unit_SummarizeAbilityGroupLearning(unit, (u8)row[1].id, learningTotals);
    {
        u16 limitSum = learningTotals[1];
        row[1].learningProgressSum = learningTotals[0];
        row[1].learningLimitSum = limitSum;
    }
    if (row[1].learningProgressSum == row[1].learningLimitSum) {
        row[1].f24 = 1;
    }
    row[1].pct = row[1].learningProgressSum * 100 / row[1].learningLimitSum;
    row += 2;
    cnt = (u8)(cnt + 2);
    fixedPrefixCount = (u8)(fixedPrefixCount + 2);
    if (includeExtraGroup != 0) {
        row->id = 0x56;
        row->labelText = (u32)Msg_GetString(row->id + 0x7d0, 0, 0);
        row->f26 = 0;
        row->f25 = 0;
        row->f27 = 1;
        Unit_SummarizeAbilityGroupLearning(unit, (u8)row->id, learningTotals);
        {
            u16 limitSum = learningTotals[1];
            row->learningProgressSum = learningTotals[0];
            row->learningLimitSum = limitSum;
        }
        if (row->learningProgressSum == row->learningLimitSum) {
            row->f24 = 1;
        }
        row->pct = row->learningProgressSum * 100 / row->learningLimitSum;
        row++;
        cnt = (u8)(cnt + 1);
        fixedPrefixCount = (u8)(fixedPrefixCount + 1);
    }
    i = 1;
    goto cond;
body:
    {
        if (cnt >= self->rowCapacity - fixedPrefixCount) {
            goto done;
        }
        if (i == 0x58 || i == primaryGroupId) {
            goto next;
        }
        if (i == 0x56 && includeExtraGroup != 0) {
            goto next;
        }
        groupRecord = AbilityGroup_GetData(i);
        AbilityGroup_CopyUnitMask((u8 *)groupRecord + 4, unitMask);
        if (BitArray_Test(unitMask, unitMaskIndex) == 0 && !groupRecord->fl4) {
            goto next;
        }
        markedAbilityCount = Unit_SummarizeAbilityGroupLearning(unit, (u8)i, learningTotals);
        if (i != primaryGroupId) {
            if (!groupRecord->fl4 && markedAbilityCount == 0) {
                goto next;
            }
        }
        row->id = i;
        row->labelText = (u32)Msg_GetString(row->id + 0x7d0, 0, 0);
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
            row->f24 = 1;
        }
        row->pct = row->learningProgressSum * 100 / row->learningLimitSum;
        row++;
        cnt = (u8)(cnt + 1);
    next:
        i++;
    }
cond:
    if (i < 0x60) goto body;
done:
    PartyMenu_SortAbilityGroupRows(self->rows + fixedPrefixCount, cnt - fixedPrefixCount);
    UiList_ConfigureGrid(self->listChild, self->listChild->h9e, cnt, 0);
    self->initialRowIndex = 0;
    row = self->rows;
    if ((u8)Unit_GetProperty(unit, 0xb) != 0) {
        row->f25 = 1;
    }
    i = 0;
    goto cond2;
body2:
    if (row->id == self->selectionGroupId) {
        self->initialRowIndex = i;
        goto done2;
    }
    i++;
    row++;
cond2:
    if (i < cnt) goto body2;
done2:
    UiList_SetScrollAndSelection(self->listChild, 0, self->initialRowIndex, 0);
    if (self->initialRowIndex == 0) {
        UiTextPanel_SetNormalBrightnessById(0x24, 0);
    }
    {
        PartyMenuAbilityGroupGridAccess *listChild = self->listChild;
        s32 idx;
        row = self->rows;
        if (listChild == 0) {
            idx = 0;
        } else {
            idx = listChild->h9e * (listChild->ha6 + listChild->ha4) + (listChild->ha8 + listChild->ha2);
        }
        selectedGroupId = (u16)(u16)row[idx].id;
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
        u8 *labelElement = UiElement_FindById(self->x24, 0x10);
        UiText_SetString(labelElement, Msg_GetString((u8)Unit_GetProperty(unit, 0xb) + 0x7d0, 0, 0), 0);
    }
    {
        u16 windowHeight = self->windowHeight;
        s16 y = UiTextPanel_GetMinimumGroupY(0) - windowHeight - 1;
        UiObj_SetRect(self, self->windowX, y, self->windowWidth, windowHeight);
    }
    UiList_RebuildHitRects(self->listChild, self->x88, 0xffff, 0);
    self->w21c |= 0x200000;
    return 0;
}
