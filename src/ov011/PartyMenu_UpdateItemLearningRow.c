#include "types.h"

typedef struct {
    u32 labelText;
    u16 h4;
    u16 h6;
    u32 lo : 8;
    u32 mid : 8;
    s32 b16 : 1;
    s32 b17 : 1;
    s32 b18 : 1;
} PartyMenuItemLearningRowAccess;

typedef struct {
    u8 pad0[0x200];
    u8 paletteIndex;
    u8 pad201[3];
    s32 f204 : 1;
} PartyMenuLearningImageAccess;

typedef struct {
    u8 pad0[8];
    u32 w8;
} PartyMenuLearningElementAccess;

typedef struct {
    u8 pad0[8];
    u32 pad22 : 22;
    s32 f22 : 1;
} PartyMenuLearningMarkerAccess;

typedef struct {
    u8 pad0[0x84];
    u32 w84;
} PartyMenuLearningContextAccess;

typedef struct {
    u8 pad0[0x7c];
    void *listChild;
    u8 pad80[4];
    PartyMenuLearningContextAccess *context;
    u8 pad88[0x218 - 0x88];
    u8 *rowStorage;
} PartyMenuItemLearningWindowAccess;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern PartyMenuLearningElementAccess *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern s32 AbilityProgress_GetDisplayValue(u32);
extern void UiNumber_SetValue(void *, s32, s32);
extern void UiElement_SetAssociatedImageWidthPercent(void *, u32);
extern void UiImage_SetTexture(void *, u32);
extern void UiImage_QueueTextureUpload(void *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(void *, u32);

s32 PartyMenu_UpdateItemLearningRow(PartyMenuItemLearningWindowAccess *self, void *rowElements, s32 b, s32 rowIndex) {
    u8 *rowStorage = self->rowStorage;
    PartyMenuItemLearningRowAccess *learningRow = (PartyMenuItemLearningRowAccess *)(rowStorage + 0x6a0) + (rowIndex + 1);
    PartyMenuLearningImageAccess *rowImage = (PartyMenuLearningImageAccess *)(rowStorage + 0x88) + rowIndex;
    s32 progressVisibility = learningRow->b18;
    PartyMenuLearningElementAccess *element;
    if (learningRow->b16) {
        progressVisibility = 0;
    }
    UiList_UpdateSelectedRowMarker(self->listChild, b, rowIndex);
    UiText_SetString(UiElement_FindById(rowElements, 0xc), learningRow->labelText, 0);
    element = UiElement_FindById(rowElements, 0xd);
    UiElement_SetVisibleWithChildren(element, progressVisibility);
    if (progressVisibility != 0) {
        UiNumber_SetValue(element, 0, AbilityProgress_GetDisplayValue(learningRow->lo));
    }
    element = UiElement_FindById(rowElements, 5);
    UiElement_SetVisibleWithChildren(element, progressVisibility);
    if (progressVisibility != 0) {
        UiElement_SetAssociatedImageWidthPercent(element, learningRow->mid);
    }
    element = UiElement_FindById(rowElements, 0x11);
    if (rowImage->f204) {
        UiImage_SetTexture(element, self->context->w84);
        UiImage_QueueTextureUpload(element, 0, rowImage, 0x200);
        rowImage->f204 = 0;
    }
    UiImage_SetPaletteIndex(element, rowImage->paletteIndex);
    element->w8 |= 0x400000;
    ((PartyMenuLearningMarkerAccess *)UiElement_FindById(rowElements, 0x18))->f22 = learningRow->b16;
    return 1;
}
