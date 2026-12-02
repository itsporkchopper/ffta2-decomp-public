#include "ui_object.h"
#include "ui_list.h"


typedef struct {
    u8 pad0[0x8e];
    u16 abilityCategory;
    s32 f90 : 1;
    s32 pad90b : 31;
} PartyMenuAbilityCategoryEntryAccess;


typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[0x204 - 0x80];
    s32 requestedRowIndex;
    u8 pad208[0x214 - 0x208];
    s32 selectionIndex;
    PartyMenuAbilityCategoryEntryAccess *rowStorage;
} PartyMenuAbilityCategoryWindowAccess;

extern void *PartyMenu_GetSelectedEntry(PartyMenuAbilityCategoryWindowAccess *);
extern void PartyMenu_ShowSharedMessagePanelIfNeeded(PartyMenuAbilityCategoryWindowAccess *);
extern void PartyMenu_ShowMessagePanelForView(PartyMenuAbilityCategoryWindowAccess *, s32, s32);
extern s32 PartyMenu_EnsureAndClearWindowStorage(PartyMenuAbilityCategoryWindowAccess *, s32);
extern s32 PartyMenu_BuildAbilityCategoryRows(PartyMenuAbilityCategoryWindowAccess *);
extern s32 PartyMenu_GetEntryMode(void);
extern UiElement *UiElement_FindById(void *, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowAbilityCategory(u16);
extern void ItemInfo_SetAbilityCategory(u16);

s32 PartyMenu_PrepareAbilityCategoryWindow(PartyMenuAbilityCategoryWindowAccess *self) {
    s32 rowCount;
    s32 detailView;
    s32 selectedRowIndex;
    PartyMenuAbilityCategoryEntryAccess *categoryEntry;
    s32 j;
    u16 abilityCategory;
    PartyMenu_GetSelectedEntry(self);
    PartyMenu_ShowSharedMessagePanelIfNeeded(self);
    PartyMenu_ShowMessagePanelForView(self, 5, 0x23c1);
    PartyMenu_EnsureAndClearWindowStorage(self, 0x2e4);
    rowCount = PartyMenu_BuildAbilityCategoryRows(self);
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        UiElement *element = UiElement_FindById(&((UiObj *)self)->elementStorage, 0xe);
        element->flagsWord |= UI_ELEMENT_FLAG_BOUNDS_COLLECTION;
    }
    categoryEntry = self->rowStorage;
    if (self->requestedRowIndex < 0) {
        j = 0;
        goto cond;
    body:
        if (!categoryEntry->f90) {
            self->requestedRowIndex = j;
            goto done;
        }
        j++;
        categoryEntry++;
    cond:
        if (j < rowCount) goto body;
    }
done:
    self->selectionIndex = self->requestedRowIndex;
    UiList_SetScrollAndSelection(self->listChild, 0, self->selectionIndex, 0);
    detailView = ItemInfo_GetDetailView();
    if (self->listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = self->listChild->scrollColumn + self->listChild->cursorColumn + self->listChild->columnCount * (self->listChild->scrollRow + self->listChild->cursorRow);
    }
    abilityCategory = self->rowStorage[selectedRowIndex].abilityCategory;
    if (detailView != 4) {
        ItemInfo_ShowAbilityCategory(abilityCategory);
    } else if (detailView == 4) {
        ItemInfo_SetAbilityCategory(abilityCategory);
    }
    return 0;
}
