#include "ui_object.h"

typedef struct { u16 a, b; } Pt;

typedef struct { Pt p[4]; } UiNumberPairTransitionDataView;

typedef struct {
    UiObj base;
    u8 lifecycleState;
    u8 secondValue;
    u8 firstValue;
} UiNumberPairWindowView;

typedef struct {
    u32 messageId;
    u32 firstValue;
    u32 secondValue;
} UiNumberPairMessage;


typedef struct { u32 pad[10]; void *numberPairWindow; } UiNumberPairRegistryView;

extern UiNumberPairRegistryView gUiWindows;
extern void *gUiWindowSharedStatusLayoutResource;
extern const UiNumberPairTransitionDataView gUiWindowNumberPairTransitionPreset;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, void *parentObject);
extern void *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiImage_SetRelativePolygonId(void *image, s32 polygonIdOffset);
extern void UiNumber_UpdateDigitImages(void *images, s32 base, s32 fieldWidth, s32 formatFlags, s32 value);
extern void UiObj_SetRect(void *object, s16 x, s16 y, s32 width, u16 height);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *treeCursor);
extern void UiObj_Destroy(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleNumberPairMessage(UiNumberPairWindowView *object, UiNumberPairMessage *message)
{
    switch (message->messageId) {
    case 1: {
        UiLayoutHeader *layoutHeader;
        UiNumberPairTransitionDataView transitionDescriptors;
        void *firstDigitImages;
        void *secondDigitImages;
        void *layoutResource;
        layoutResource = gUiWindowSharedStatusLayoutResource;
        if (object == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&object->base.elementStorage, layoutResource, 0, object);
        }
        gUiWindows.numberPairWindow = object;
        object->lifecycleState = 0;
        object->firstValue = message->firstValue;
        object->secondValue = message->secondValue;
        firstDigitImages = UiElement_FindById(&object->base.elementStorage, 2);
        UiImage_SetRelativePolygonId(firstDigitImages, 0);
        UiNumber_UpdateDigitImages(firstDigitImages, 3, 1, 0, object->firstValue);
        UiImage_SetRelativePolygonId(UiElement_FindById(&object->base.elementStorage, 4), 0);
        secondDigitImages = UiElement_FindById(&object->base.elementStorage, 3);
        UiImage_SetRelativePolygonId(secondDigitImages, 0);
        UiNumber_UpdateDigitImages(secondDigitImages, 3, 1, 0, object->secondValue);
        UiImage_SetRelativePolygonId(UiElement_FindById(&object->base.elementStorage, 5), 0);
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionDescriptors = gUiWindowNumberPairTransitionPreset;
        UiObj_ConfigureTransitions(object, &transitionDescriptors);
        UiObj_ShowTree(object);
        break;
    }
    case 3:
        object->lifecycleState = 1;
        break;
    case 5:
        object->lifecycleState = 2;
        break;
    case 6:
        object->lifecycleState = 3;
        UiObj_Destroy(object);
        break;
    case 2:
        gUiWindows.numberPairWindow = 0;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
