#include "ui_element.h"

typedef struct {
    u32 labelText;
    u16 h4;
    u16 h6;
    u32 progressDivisor : 8;
    u32 progressPercent : 8;
    s32 progressHighBitSet : 1;
    s32 disabled : 1;
    s32 learningProgressEnabled : 1;
} PartyMenuAbilityEntryAccess;


typedef struct {
    u8 pad0[0x7c];
    void *listChild;
    u8 pad80[0x218 - 0x80];
    u8 *rowStorage;
} PartyMenuAbilityWindowAccess;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern UiElement *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern u32 AbilityProgress_GetDisplayValue(u32);
extern void UiNumber_SetValue(void *, s32, u32);
extern void UiElement_SetDimmedWithChildren(void *, u8);
extern void UiElement_SetAssociatedImageWidthPercent(void *, u32);

s32 PartyMenu_UpdateAlternateAbilityListRow(PartyMenuAbilityWindowAccess *self, void *rowElementStorage, s32 unused, s32 rowIndex) {
    PartyMenuAbilityEntryAccess *abilityEntry = (PartyMenuAbilityEntryAccess *)(self->rowStorage + 0x84 + rowIndex * 12);
    s32 progressVisible;
    UiElement *element;
    progressVisible = abilityEntry->learningProgressEnabled;
    if (abilityEntry->progressHighBitSet) {
        progressVisible = 0;
    }
    UiList_UpdateSelectedRowMarker(self->listChild, unused, rowIndex);
    element = UiElement_FindById(rowElementStorage, 5);
    UiText_SetString(element, abilityEntry->labelText, 0);
    element->dimmed = abilityEntry->disabled;
    element = UiElement_FindById(rowElementStorage, 0xe);
    UiElement_SetVisibleWithChildren(element, progressVisible);
    if (progressVisible != 0) {
        UiNumber_SetValue(element, 0, AbilityProgress_GetDisplayValue(abilityEntry->progressDivisor));
        UiElement_SetDimmedWithChildren(element, abilityEntry->disabled);
    }
    element = UiElement_FindById(rowElementStorage, 8);
    UiElement_SetVisibleWithChildren(element, progressVisible);
    if (progressVisible != 0) {
        UiElement_SetAssociatedImageWidthPercent(element, abilityEntry->progressPercent);
        UiElement_SetDimmedWithChildren(element, abilityEntry->disabled);
    }
    element = UiElement_FindById(rowElementStorage, 0xd);
    element->visible = abilityEntry->progressHighBitSet;
    element->dimmed = 0;
    return 1;
}
