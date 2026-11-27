#include "types.h"

typedef struct {
    u8 pad0[0xb9];
    s8 b9;
} PartyMenuAbilityListAccess;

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
    u8 pad0[8];
    u32 w8;
} PartyMenuAbilityElementAccess;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    u16 h1e;
    u16 width;
    u16 height;
    u8 x24[0x7c - 0x24];
    PartyMenuAbilityListAccess *listChild;
    u8 pad80[4];
    PartyMenuAbilityContextAccess *context;
    u8 x88[0x204 - 0x88];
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
extern PartyMenuAbilityElementAccess *UiElement_FindById(void *, s32);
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
    PartyMenuAbilityListAccess *listChild;
    u32 useAlternateElements;
    u8 paletteIndex;
    u8 textureRectIndex;
    PartyMenuAbilityElementAccess *element;
    u32 n;
    u32 fl;
    PartyMenu_GetSelectedEntry(self);
    headingMessageId = 0;
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        UiElement_FindById(self->x24, 0x20)->w8 |= 0x40000000;
    }
    context = self->context;
    if (context->viewCode == 0x10) {
        context->returnViewCode = 5;
        if (self->listChild != 0) {
            self->listChild->b9 = -1;
        }
    } else {
        context->returnViewCode = 4;
        if (self->listChild != 0) {
            self->listChild->b9 = 1;
        }
    }
    if (self->abilityListMode == 0x65) {
        self->context->viewArgument0 = 1;
        self->context->viewArgument1 = self->requestArgument0;
        self->context->returnViewCode = 0x11;
        if (self->listChild != 0) {
            self->listChild->b9 = -1;
        }
    }
    fl = *(u32 *)((u8 *)self + 0x21c);
    fl &= ~0x400;
    fl |= 0x200000;
    *(u32 *)((u8 *)self + 0x21c) = fl;
    PartyMenu_EnsureAndClearWindowStorage(self, 0x384);
    PartyMenu_BuildAbilityGroupChoices(self);
    self->selectionIndex = 0;
    n = PartyMenu_BuildAbilityRows(self, PartyMenu_GetAbilityGroupSelector(self), &headingMessageId, &self->selectionIndex);
    UiList_ConfigureGrid(self->listChild, *(s16 *)((u8 *)self->listChild + 0x9e), (u16)n, 0);
    if (self->context->viewCode == 0x10) {
        UiList_SetScrollAndSelection(self->listChild, 0, self->selectionIndex, 0);
    }
    useAlternateElements = 0;
    paletteIndex = useAlternateElements;
    if (self->abilityListMode == 0x65 || PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6 || PartyMenu_GetEntryMode() == 1 || PartyMenu_GetEntryMode() == 2) {
        useAlternateElements = 1;
    }
    self->f20 = useAlternateElements;
    useAlternateElements != 0 ? (element = UiElement_FindById(self->x24, 0x15)) : (element = UiElement_FindById(self->x24, 0x10));
    UiText_SetString(element, Msg_GetString(headingMessageId, 0, 0), 0);
    useAlternateElements != 0 ? (element = UiElement_FindById(self->x24, 0x14)) : (element = UiElement_FindById(self->x24, 0xf));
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
        u16 height = self->height;
        s16 y = UiTextPanel_GetMinimumGroupY(0) - height - 1;
        UiObj_SetRect(self, self->x, y, self->width, height);
    }
    UiList_RebuildHitRects(self->listChild, self->x88, 0xffff, 0);
    PartyMenu_ShowAbilityListMessagePanel(self);
    return 0;
}
