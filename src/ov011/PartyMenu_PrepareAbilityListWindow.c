#include "ui_object.h"
#include "ui_list.h"


typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
    u8 pad5ee[0x5f4 - 0x5ee];
    u32 viewArgument0;
    u32 viewArgument1;
    u32 w5fc;
    u16 returnViewCode;
} PartyMenuAbilityContextAccess;


typedef struct {
    UiObj base;
    UiList *listChild;
    u8 pad80[4];
    PartyMenuAbilityContextAccess *context;
    u8 hitRects[0x204 - 0x88];
    u32 requestArgument0;
    u32 abilityListMode;
    u8 pad20c[0x214 - 0x20c];
    u32 selectionIndex;
    u8 pad218[4];
    s32 pad0f : 20;
    s32 f20 : 1;
} PartyMenuAbilityWindowAccess;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuAbilityWindowAccess *);
extern s32 PartyMenu_GetEntryMode(void);
extern UiElement *UiElement_FindById(void *, s32);
extern void PartyMenu_EnsureAndClearWindowStorage(PartyMenuAbilityWindowAccess *, s32);
extern void PartyMenu_BuildAbilityGroupChoices(PartyMenuAbilityWindowAccess *);
extern u8 PartyMenu_GetAbilityGroupSelector(PartyMenuAbilityWindowAccess *);
extern u32 PartyMenu_BuildAbilityRows(PartyMenuAbilityWindowAccess *, u8, u16 *, u32 *);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, u32, s32);
extern u8 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u8);
extern void UiImage_SetPaletteIndex(void *, u8);
extern s32 UiTextPanel_GetMinimumGroupY(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);
extern void PartyMenu_ShowAbilityListMessagePanel(PartyMenuAbilityWindowAccess *);

#pragma opt_lifetimes off
s32 PartyMenu_PrepareAbilityListWindow(PartyMenuAbilityWindowAccess *self) {
    PartyMenuAbilityContextAccess *context;
    u16 headingMessageId;
    UiList *listChild;
    u32 useAlternateElements;
    u8 paletteIndex;
    u8 textureRectIndex;
    UiElement *element;
    u32 rowCount;
    u32 fl;
    PartyMenu_GetSelectedEntry(self);
    headingMessageId = 0;
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        UiElement_FindById(&self->base.elementStorage, 0x20)->flagsWord |= UI_ELEMENT_FLAG_BOUNDS_COLLECTION;
    }
    context = self->context;
    if (context->viewCode == 0x10) {
        context->returnViewCode = 5;
        if (self->listChild != 0) {
            self->listChild->confirmSoundId = -1;
        }
    } else {
        context->returnViewCode = 4;
        if (self->listChild != 0) {
            self->listChild->confirmSoundId = 1;
        }
    }
    if (self->abilityListMode == 0x65) {
        self->context->viewArgument0 = 1;
        self->context->viewArgument1 = self->requestArgument0;
        self->context->returnViewCode = 0x11;
        if (self->listChild != 0) {
            self->listChild->confirmSoundId = -1;
        }
    }
    fl = *(u32 *)((u8 *)self + 0x21c);
    fl &= ~0x400;
    fl |= 0x200000;
    *(u32 *)((u8 *)self + 0x21c) = fl;
    PartyMenu_EnsureAndClearWindowStorage(self, 0x384);
    PartyMenu_BuildAbilityGroupChoices(self);
    self->selectionIndex = 0;
    rowCount = PartyMenu_BuildAbilityRows(self, PartyMenu_GetAbilityGroupSelector(self), &headingMessageId, &self->selectionIndex);
    UiList_ConfigureGrid(self->listChild, self->listChild->columnCount, (u16)rowCount, 0);
    if (self->context->viewCode == 0x10) {
        UiList_SetScrollAndSelection(self->listChild, 0, self->selectionIndex, 0);
    }
    useAlternateElements = 0;
    paletteIndex = useAlternateElements;
    if (self->abilityListMode == 0x65 || PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6 || PartyMenu_GetEntryMode() == 1 || PartyMenu_GetEntryMode() == 2) {
        useAlternateElements = 1;
    }
    self->f20 = useAlternateElements;
    useAlternateElements != 0 ? (element = UiElement_FindById(&self->base.elementStorage, 0x15)) : (element = UiElement_FindById(&self->base.elementStorage, 0x10));
    UiText_SetString(element, Msg_GetString(headingMessageId, 0, 0), 0);
    useAlternateElements != 0 ? (element = UiElement_FindById(&self->base.elementStorage, 0x14)) : (element = UiElement_FindById(&self->base.elementStorage, 0xf));
    textureRectIndex = UiImage_GetDescriptorTextureRectIndex(element);
    switch (self->abilityListMode) {
    case 0x63:
        textureRectIndex = (textureRectIndex + 1) & 0xff;
        break;
    case 0x64:
        textureRectIndex = (textureRectIndex + 2) & 0xff;
        paletteIndex = 1;
        break;
    }
    UiImage_SetTextureRectIndex(element, textureRectIndex);
    UiImage_SetPaletteIndex(element, paletteIndex);
    {
        u16 height = self->base.heightBits;
        s16 y = UiTextPanel_GetMinimumGroupY(0) - height - 1;
        UiObj_SetRect(self, self->base.x, y, self->base.widthBits, height);
    }
    UiList_RebuildHitRects(self->listChild, self->hitRects, 0xffff, 0);
    PartyMenu_ShowAbilityListMessagePanel(self);
    return 0;
}
