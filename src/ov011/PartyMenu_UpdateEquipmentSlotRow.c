#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 pad8 : 22;
    u32 visible : 1;
    u32 pad23 : 4;
    u32 dimmed : 1;
    u32 pad28 : 4;
    s16 positionX;
    u8 pade[2];
    s16 width;
} PartyMenuEquipmentRowElementPrefixView;

typedef struct {
    u8 pad0[0x66];
    u16 changedEquipmentSlotMask;
} PartyMenuEquipmentChangeEntryPrefixView;

typedef struct {
    u8 pad0[0x6c];
    PartyMenuEquipmentChangeEntryPrefixView *selectedEntryRecord;
    u8 pad70[0x80 - 0x70];
    void *itemIconTexture;
} PartyMenuEquipmentIconContextPrefixView;

typedef struct {
    u8 pad0[0x80];
    u8 iconPaletteIndex;
    u8 pad81[3];
    s32 iconUploadPending : 1;
    s32 pad84 : 31;
    void *labelText;
    u16 itemId;
    u8 pad8e[2];
    s32 dimmed : 1;
    s32 pad90 : 31;
    u8 pad94[0x94 - 0x94];
} PartyMenuEquipmentSlotRowView;

typedef struct {
    u8 pad0[0x7c];
    void *listWidget;
    u8 pad80[0x84 - 0x80];
    PartyMenuEquipmentIconContextPrefixView *menuContext;
    u8 pad88[0x218 - 0x88];
    u8 *rows;
} PartyMenuEquipmentSlotWindowPrefixView;

extern PartyMenuEquipmentRowElementPrefixView *UiElement_FindById(void *, s32);
extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern s32 UiElement_GetLayoutRelativeX(PartyMenuEquipmentRowElementPrefixView *);
extern void UiElements_SetListRowTextYOffset(void *, s8);
extern void UiText_SetString(PartyMenuEquipmentRowElementPrefixView *, void *, s32);
extern s32 UiColor_Get(s32);
extern void UiText_SetColor(PartyMenuEquipmentRowElementPrefixView *, s32);
extern void UiImage_SetTexture(PartyMenuEquipmentRowElementPrefixView *, void *);
extern void UiImage_QueueTextureUpload(PartyMenuEquipmentRowElementPrefixView *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(PartyMenuEquipmentRowElementPrefixView *, u8);

#pragma opt_lifetimes off
s32 PartyMenu_UpdateEquipmentSlotRow(PartyMenuEquipmentSlotWindowPrefixView *window, void *rowElementStorage, s32 a, s32 rowIndex) {
    PartyMenuEquipmentSlotRowView *row = (PartyMenuEquipmentSlotRowView *)(window->rows + rowIndex * 0x94);
    PartyMenuEquipmentRowElementPrefixView *element;
    s32 specialRowShiftWidth;
    element = UiElement_FindById(rowElementStorage, 6);
    specialRowShiftWidth = element->width;
    element->visible = rowIndex != 5;
    UiList_UpdateSelectedRowMarker(window->listWidget, a, rowIndex);
    element = UiElement_FindById(rowElementStorage, 2);
    if (rowIndex != 5) {
        element->positionX = UiElement_GetLayoutRelativeX(element);
    } else {
        element->positionX = UiElement_GetLayoutRelativeX(element) - specialRowShiftWidth;
    }
    element = UiElement_FindById(rowElementStorage, 3);
    if (rowIndex != 5) {
        element->positionX = UiElement_GetLayoutRelativeX(element);
    } else {
        element->positionX = UiElement_GetLayoutRelativeX(element) - specialRowShiftWidth;
    }
    element = UiElement_FindById(rowElementStorage, 4);
    if (rowIndex != 5) {
        element->positionX = UiElement_GetLayoutRelativeX(element);
    } else {
        element->positionX = UiElement_GetLayoutRelativeX(element) - specialRowShiftWidth;
    }
    UiElements_SetListRowTextYOffset(rowElementStorage, rowIndex != 5 ? 0 : 3);
    element = UiElement_FindById(rowElementStorage, 5);
    UiText_SetString(element, row->labelText, 0);
    element->dimmed = row->dimmed;
    if (rowIndex != 5) {
        element->positionX = UiElement_GetLayoutRelativeX(element);
        if (window->menuContext->selectedEntryRecord->changedEquipmentSlotMask & (1 << rowIndex)) {
            UiText_SetColor(element, UiColor_Get(0x2a));
        } else {
            UiText_SetColor(element, UiColor_Get(0));
        }
    } else {
        UiText_SetColor(element, UiColor_Get(0));
        element->positionX = UiElement_GetLayoutRelativeX(element) - specialRowShiftWidth;
    }
    element = UiElement_FindById(rowElementStorage, 7);
    element->visible = row->itemId != 0;
    if (row->iconUploadPending) {
        UiImage_SetTexture(element, window->menuContext->itemIconTexture);
        UiImage_QueueTextureUpload(element, 0, row, 0x80);
        row->iconUploadPending = 0;
    }
    UiImage_SetPaletteIndex(element, row->iconPaletteIndex);
    return 1;
}
