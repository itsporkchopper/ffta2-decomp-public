#include "ui_object.h"

typedef struct PercentValueTransitionPair {
    u16 descriptorHalfwords[8];
} PercentValueTransitionPair;

typedef struct PercentValueWindowPrefixView {
    UiObj base;
    u8 lifecyclePhase;
    u8 percentInput;
    u16 valueInputBits;
    s16 minusSignXGap;
} PercentValueWindowPrefixView;

typedef struct PercentValueRegistryView {
    u8 pad[0x20];
    PercentValueWindowPrefixView *percentValueWindow;
} PercentValueRegistryView;

extern PercentValueRegistryView gUiWindows;
extern void *gUiWindowSharedStatusLayoutResource;
extern PercentValueTransitionPair gUiWindowPercentAndValueTransitions;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, PercentValueWindowPrefixView *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiObj_SetRect(PercentValueWindowPrefixView *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ConfigureTransitions(PercentValueWindowPrefixView *object, void *descriptors);
extern s32 Stub_ReturnZero(PercentValueWindowPrefixView *o, s32 a);

s32 UiWindow_HandlePercentAndValueMessage(PercentValueWindowPrefixView *self, s32 *msg)
{
    UiLayoutHeader *layoutRect;
    UiElement *minusSignElement;
    UiElement *firstValueDigitElement;
    PercentValueTransitionPair transitions;
    void *layoutResource;

    switch (*msg) {
    case 1:
        layoutResource = gUiWindowSharedStatusLayoutResource;
        if (self == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&self->base.elementStorage, layoutResource, 3, self);
        }
        gUiWindows.percentValueWindow = self;
        self->percentInput = 0;
        self->valueInputBits = 0;
        minusSignElement = UiElement_FindById(&self->base.elementStorage, 0xe);
        firstValueDigitElement = UiElement_FindById(&self->base.elementStorage, 0xb);
        self->minusSignXGap = firstValueDigitElement->x - minusSignElement->x;
        UiObj_SetRect(self, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gUiWindowPercentAndValueTransitions;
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
        gUiWindows.percentValueWindow = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
