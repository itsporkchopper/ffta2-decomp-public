#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} PartyMenuAbilityCategoryContextAccess;

typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[4];
    PartyMenuAbilityCategoryContextAccess *context;
    u8 pad88[0x212 - 0x88];
    u16 messageId;
    u8 pad214[4];
    u8 *rowStorage;
} PartyMenuAbilityCategoryClearAccess;

extern u8 *PartyMenu_GetSelectedEntry(void *);
extern s32 Unit_PreviewEquipmentAbilityChange(u8 *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void PartyMenu_ApplyAbilityCategoryClear(void *, s32);

s32 PartyMenu_ProcessAbilityCategoryClearRequest(PartyMenuAbilityCategoryClearAccess *self, s32 message) {
    UiList *listChild = self->listChild;
    s32 selectedRowIndex;
    u8 *categoryRow;
    u8 *unit;
    if (listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
    }
    categoryRow = self->rowStorage + selectedRowIndex * 0x94;
    unit = PartyMenu_GetSelectedEntry(self);
    if (self->context->viewCode != 5) {
        return 0;
    }
    if (*(u16 *)(categoryRow + 0x8c) == 0 || *(u16 *)(categoryRow + 0x8e) == 0x60 || *(u16 *)(categoryRow + 0x8e) == 0x62) {
        Sound_PlayMenuEffect(0xa);
        return 0;
    }
    if (*(u16 *)(categoryRow + 0x8e) == 0x64 && Unit_PreviewEquipmentAbilityChange(unit, 0) != 0) {
        self->messageId = 0xcb26;
        return 1;
    }
    PartyMenu_ApplyAbilityCategoryClear(self, message);
    return 0;
}
