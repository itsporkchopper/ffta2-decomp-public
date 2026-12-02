#include "ui_element.h"

typedef struct {
    u8 pad0[0x88];
    u32 labelText;
    u16 h8c;
    u16 categoryCode;
    s32 f0 : 1;
    s32 f1 : 1;
} PartyMenuAbilityCategoryRowAccess;


typedef struct {
    u8 pad0[0x7c];
    void *listChild;
    u8 pad80[0x218 - 0x80];
    PartyMenuAbilityCategoryRowAccess *rows;
} PartyMenuAbilityCategoryWindowAccess;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern UiElement *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern s32 UiColor_Get(s32);
extern void UiText_SetColor(void *, s32);
extern u32 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern void UiImage_SetPaletteIndex(void *, s32);

s32 PartyMenu_UpdateAbilityCategoryRow(PartyMenuAbilityCategoryWindowAccess *self, void *rowElements, s32 unused, s32 rowIndex) {
    PartyMenuAbilityCategoryRowAccess *row = &self->rows[rowIndex];
    UiElement *element;
    s32 paletteIndex;
    u32 textureRectIndex;
    paletteIndex = 0;
    UiList_UpdateSelectedRowMarker(self->listChild, unused, rowIndex);
    element = UiElement_FindById(rowElements, 8);
    UiText_SetString(element, row->labelText, paletteIndex);
    if (row->f0 && !row->f1) {
        element->flagsWord |= UI_ELEMENT_FLAG_DIMMED;
    } else {
        element->flagsWord &= ~UI_ELEMENT_FLAG_DIMMED;
    }
    if (row->f0 && row->f1) {
        UiText_SetColor(element, UiColor_Get(0x2a));
    } else {
        UiText_SetColor(element, UiColor_Get(0));
    }
    element = UiElement_FindById(rowElements, 0xa);
    textureRectIndex = UiImage_GetDescriptorTextureRectIndex(element);
    switch (row->categoryCode) {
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
    return 1;
}
