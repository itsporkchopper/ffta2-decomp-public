#include "types.h"
#include "ui_list.h"

typedef struct {
    u8 pad0[0x8c];
    u16 abilityOrGroupId;
    u16 abilityCategory;
    u32 f90 : 1;
    u32 g90 : 1;
    u32 pad90 : 30;
} PartyMenuAbilityCategoryEntryAccess;


typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} PartyMenuAbilityCategoryContextAccess;

typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[0x84 - 0x80];
    PartyMenuAbilityCategoryContextAccess *context;
    u8 pad88[0x218 - 0x88];
    PartyMenuAbilityCategoryEntryAccess *rowStorage;
    s32 pad21c : 11;
    s32 skipListResize : 1;
} PartyMenuAbilityCategoryWindowAccess;

extern void *PartyMenu_GetSelectedEntry(PartyMenuAbilityCategoryWindowAccess *);
extern void MI_CpuFill8(void *, s32, s32);
extern u16 Unit_GetProperty(void *, s32);
extern void *Msg_GetString(s32, s32, s32);
extern s32 Unit_HasFixedLoadoutAbilityGroup(void *);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 BattleSlot_GetProperty(void *, s32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern void PartyMenu_SizeListWindowToRows(PartyMenuAbilityCategoryWindowAccess *, s32, s32, s32);

u32 PartyMenu_BuildAbilityCategoryRows(PartyMenuAbilityCategoryWindowAccess *self) {
    PartyMenuAbilityCategoryEntryAccess *categoryEntry;
    void *unit;
    u32 rowCount;
    s32 selectedRowIndex;
    s32 itemCount;
    unit = PartyMenu_GetSelectedEntry(self);
    categoryEntry = self->rowStorage;
    MI_CpuFill8(categoryEntry, 0, 0x2e4);
    categoryEntry->abilityOrGroupId = Unit_GetProperty(unit, 0xa);
    *(void **)((u8 *)categoryEntry + 0x88) = Msg_GetString((u16)(categoryEntry->abilityOrGroupId + 0x7d0), 0, 0);
    categoryEntry->abilityCategory = 0x60;
    if (self->context->viewCode == 5) {
        categoryEntry->f90 = 1;
        categoryEntry->g90 = 1;
    }
    categoryEntry[1].abilityOrGroupId = Unit_GetProperty(unit, 0xb);
    *(void **)((u8 *)categoryEntry + 0x94 + 0x88) = Msg_GetString((u16)(categoryEntry[1].abilityOrGroupId + 0x7d0), 0, 0);
    categoryEntry[1].abilityCategory = 0x61;
    categoryEntry += 2;
    if (Unit_HasFixedLoadoutAbilityGroup(unit) != 0) {
        categoryEntry->abilityOrGroupId = 0x56;
        *(void **)((u8 *)categoryEntry + 0x88) = Msg_GetString((u16)(categoryEntry->abilityOrGroupId + 0x7d0), 0, 0);
        categoryEntry->abilityCategory = 0x62;
        if (self->context->viewCode == 5) {
            categoryEntry->f90 = 1;
            categoryEntry->g90 = 1;
        }
        categoryEntry++;
    }
    categoryEntry->abilityOrGroupId = Unit_GetProperty(unit, 0x28);
    *(void **)((u8 *)categoryEntry + 0x88) = Msg_GetString((u16)(categoryEntry->abilityOrGroupId + 0xbb8), 0, 0);
    categoryEntry->abilityCategory = 0x63;
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        void *battleSlot = (void *)Unit_GetProperty(unit, 1);
        if (battleSlot != 0 && (BattleSlot_GetProperty(battleSlot, 0x38) & 0x2000)) {
            categoryEntry->f90 = 1;
        }
    }
    categoryEntry[1].abilityOrGroupId = Unit_GetProperty(unit, 0x29);
    *(void **)((u8 *)categoryEntry + 0x94 + 0x88) = Msg_GetString((u16)(categoryEntry[1].abilityOrGroupId + 0xbb8), 0, 0);
    categoryEntry[1].abilityCategory = 0x64;
    rowCount = ((u32)(categoryEntry + 2) - (u32)self->rowStorage) / 0x94;
    UiList_ConfigureGrid(self->listChild, self->listChild->columnCount, (u16)rowCount, 0);
    if (self->listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = self->listChild->scrollColumn + self->listChild->cursorColumn + self->listChild->columnCount * (self->listChild->scrollRow + self->listChild->cursorRow);
    }
    itemCount = self->listChild != 0 ? self->listChild->itemCount : 0;
    if (selectedRowIndex >= itemCount) {
        UiList_SetScrollAndSelection(self->listChild, 0, (self->listChild != 0 ? self->listChild->itemCount : 0) - 1, 0);
    }
    if (!self->skipListResize) {
        PartyMenu_SizeListWindowToRows(self, rowCount, 8, 0);
    }
    return rowCount;
}
