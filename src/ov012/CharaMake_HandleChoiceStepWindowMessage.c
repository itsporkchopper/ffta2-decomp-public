#pragma opt_lifetimes off
#include "chara_make.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern UiElement *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(UiElement *, u8);
extern void UiElement_SetOpacityWeightWithChildren(UiElement *, u8);
extern void UiElement_UpdateImagePolygonIds(UiElement *);
extern void UiElement_ClearImagePolygonIds(UiElement *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(void *, s32);

s32 CharaMake_HandleChoiceStepWindowMessage(CharaMakeChoiceStepWindow *self, u32 *msg) {
    UiLayoutHeader *layoutHeader;
    UiElement *x;
    switch (msg[0]) {
    case 1: {
        CharaMakeWindowConfig *windowConfig = (CharaMakeWindowConfig *)msg[2];
        u32 resourceArg = msg[1];
        u32 layoutSelector;
        self->state = windowConfig->state;
        layoutSelector = windowConfig->layoutSelector;
        layoutHeader = self ? UiElements_BuildFromLayout(&self->object.elementStorage, resourceArg, layoutSelector, self) : 0;
        UiElement_SetVisibleWithChildren(UiElement_FindById(&self->object.elementStorage, 0), 0);
        UiElement_SetVisibleWithChildren(UiElement_FindById(&self->object.elementStorage, 2), 0);
        UiElement_SetVisibleWithChildren(UiElement_FindById(&self->object.elementStorage, 4), 0);
        UiObj_SetRect(self, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        break;
    }
    case 8:
        x = UiElement_FindById(&self->object.elementStorage, 0);
        UiElement_SetVisibleWithChildren(x, self->state->choiceStep == 2);
        if (self->state->choiceStep == 2) {
            UiElement_SetOpacityWeightWithChildren(x, self->state->choiceOpacityBits);
            UiElement_UpdateImagePolygonIds(x);
        } else {
            UiElement_ClearImagePolygonIds(x);
        }
        x = UiElement_FindById(&self->object.elementStorage, 2);
        UiElement_SetVisibleWithChildren(x, self->state->choiceStep == 1);
        if (self->state->choiceStep == 1) {
            UiElement_SetOpacityWeightWithChildren(x, self->state->choiceOpacityBits);
            UiElement_UpdateImagePolygonIds(x);
        } else {
            UiElement_ClearImagePolygonIds(x);
        }
        x = UiElement_FindById(&self->object.elementStorage, 4);
        UiElement_SetVisibleWithChildren(x, self->state->choiceStep == 0);
        if (self->state->choiceStep == 0) {
            UiElement_SetOpacityWeightWithChildren(x, self->state->choiceOpacityBits);
            UiElement_UpdateImagePolygonIds(x);
        } else {
            UiElement_ClearImagePolygonIds(x);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
