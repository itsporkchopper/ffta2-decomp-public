#include "chara_make.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern UiElement *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(UiElement *, u8);
extern void UiElement_SetOpacityWeightWithChildren(UiElement *, u8);
extern void UiElement_UpdateImagePolygonIds(UiElement *);
extern void UiElement_ClearImagePolygonIds(UiElement *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(void *, s32);

s32 CharaMake_HandleSharedImageWindowMessage(CharaMakeImageWindow *self, u32 *msg) {
    UiLayoutHeader *layoutHeader;
    UiElement *imageElement;
    switch (msg[0]) {
    case 1: {
        CharaMakeWindowConfig *windowConfig = (CharaMakeWindowConfig *)msg[2];
        u32 resourceArg = msg[1];
        u32 layoutSelector;
        self->state = windowConfig->state;
        self->imageElementId = windowConfig->imageElementId;
        self->unk_84 = windowConfig->unk_08;
        layoutSelector = windowConfig->layoutSelector;
        layoutHeader = self ? UiElements_BuildFromLayout(&self->object.elementStorage, resourceArg, layoutSelector, self) : 0;
        imageElement = UiElement_FindById(&self->object.elementStorage, self->imageElementId);
        UiElement_SetVisibleWithChildren(imageElement, 0);
        UiObj_SetRect(self, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        break;
    }
    case 8:
        imageElement = UiElement_FindById(&self->object.elementStorage, self->imageElementId);
        UiElement_SetVisibleWithChildren(imageElement, self->state->imageOpacity > 0);
        if (self->state->imageOpacity > 0) {
            UiElement_SetOpacityWeightWithChildren(imageElement, self->state->imageOpacity);
            UiElement_UpdateImagePolygonIds(imageElement);
        } else {
            UiElement_ClearImagePolygonIds(imageElement);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
