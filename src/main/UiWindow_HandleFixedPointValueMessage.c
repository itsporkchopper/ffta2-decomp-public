#include "ui_object.h"


typedef struct UiFixedPointValueTransitionPair {
    u16 descriptorHalfwords[8];
} UiFixedPointValueTransitionPair;

typedef struct UiFixedPointValueWindowView {
    UiObj base;
    u8 lifecyclePhase;
    u8 f7d;
    u16 fixedPointValue;
} UiFixedPointValueWindowView;

typedef struct UiFixedPointValueRegistryView {
    u8 pad[0x18];
    UiFixedPointValueWindowView *fixedPointValueWindow;
} UiFixedPointValueRegistryView;

extern UiFixedPointValueRegistryView gUiWindows;
extern void *gUiWindowSharedStatusLayoutResource;
extern UiFixedPointValueTransitionPair gUiWindowFixedPointValueTransitionPreset;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, UiFixedPointValueWindowView *parentObject);
extern void UiObj_SetRect(UiFixedPointValueWindowView *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ConfigureTransitions(UiFixedPointValueWindowView *object, void *descriptors);
extern s32 Stub_ReturnZero(UiFixedPointValueWindowView *o, s32 a);

s32 UiWindow_HandleFixedPointValueMessage(UiFixedPointValueWindowView *self, s32 *msg)
{
    UiLayoutHeader *layoutRect;
    UiFixedPointValueTransitionPair transitions;
    void *layoutResource;

    switch (*msg) {
    case 1:
        layoutResource = gUiWindowSharedStatusLayoutResource;
        if (self == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&self->base.elementStorage, layoutResource, 6, self);
        }
        gUiWindows.fixedPointValueWindow = self;
        self->fixedPointValue = 0;
        UiObj_SetRect(self, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gUiWindowFixedPointValueTransitionPreset;
        UiObj_ConfigureTransitions(self, &transitions);
        break;
    case 3:
        self->lifecyclePhase = 3;
        break;
    case 5:
        self->lifecyclePhase = 4;
        break;
    case 4:
        self->lifecyclePhase = 5;
        break;
    case 6:
        self->lifecyclePhase = 6;
        break;
    case 2:
        gUiWindows.fixedPointValueWindow = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
