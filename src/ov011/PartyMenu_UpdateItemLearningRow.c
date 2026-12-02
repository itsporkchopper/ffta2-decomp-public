#include "ui_element.h"

typedef struct {
    u32 labelText;
    u16 h4;
    u16 h6;
    u32 progressDivisor : 8;
    u32 progressPercent : 8;
    s32 progressHighBitSet : 1;
    s32 b17 : 1;
    s32 learningProgressEnabled : 1;
} PartyMenuItemLearningRowAccess;

typedef struct {
    u8 pad0[0x200];
    u8 paletteIndex;
    u8 pad201[3];
    s32 textureUploadPending : 1;
} PartyMenuLearningImageAccess;


typedef struct {
    u8 pad0[0x84];
    u32 imageTexture;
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
extern UiElement *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern s32 AbilityProgress_GetDisplayValue(u32);
extern void UiNumber_SetValue(void *, s32, s32);
extern void UiElement_SetAssociatedImageWidthPercent(void *, u32);
extern void UiImage_SetTexture(void *, u32);
extern void UiImage_QueueTextureUpload(void *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(void *, u32);

s32 PartyMenu_UpdateItemLearningRow(PartyMenuItemLearningWindowAccess *self, void *rowElements, s32 unused, s32 rowIndex) {
    u8 *rowStorage = self->rowStorage;
    PartyMenuItemLearningRowAccess *learningRow = (PartyMenuItemLearningRowAccess *)(rowStorage + 0x6a0) + (rowIndex + 1);
    PartyMenuLearningImageAccess *rowImage = (PartyMenuLearningImageAccess *)(rowStorage + 0x88) + rowIndex;
    s32 progressVisibility = learningRow->learningProgressEnabled;
    UiElement *element;
    if (learningRow->progressHighBitSet) {
        progressVisibility = 0;
    }
    UiList_UpdateSelectedRowMarker(self->listChild, unused, rowIndex);
    UiText_SetString(UiElement_FindById(rowElements, 0xc), learningRow->labelText, 0);
    element = UiElement_FindById(rowElements, 0xd);
    UiElement_SetVisibleWithChildren(element, progressVisibility);
    if (progressVisibility != 0) {
        UiNumber_SetValue(element, 0, AbilityProgress_GetDisplayValue(learningRow->progressDivisor));
    }
    element = UiElement_FindById(rowElements, 5);
    UiElement_SetVisibleWithChildren(element, progressVisibility);
    if (progressVisibility != 0) {
        UiElement_SetAssociatedImageWidthPercent(element, learningRow->progressPercent);
    }
    element = UiElement_FindById(rowElements, 0x11);
    if (rowImage->textureUploadPending) {
        UiImage_SetTexture(element, self->context->imageTexture);
        UiImage_QueueTextureUpload(element, 0, rowImage, 0x200);
        rowImage->textureUploadPending = 0;
    }
    UiImage_SetPaletteIndex(element, rowImage->paletteIndex);
    element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
    UiElement_FindById(rowElements, 0x18)->visible = learningRow->progressHighBitSet;
    return 1;
}
