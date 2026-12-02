#include "ui_object.h"
#include "ui_transition_preset.h"
typedef struct {
    UiObj base; u8 lifecyclePhase; u8 pad7d[3]; u8 savedElementXByte; u8 baseElementYByte; u8 verticalMotionPhase; u8 phaseStepCount; u8 textureFrameIndex; u8 textureFrameStepCount;
} UiItemRewardIndicatorPrefixView;
typedef struct { u32 messageId; u32 *initializationWords; } UiItemRewardIndicatorMessageView;
extern const UiTransitionPreset gUiWindowItemRewardIndicatorTransitions;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *transitionDescriptors);
extern void UiObj_ShowTree(void *object);
extern u32 UiElement_ApplyReferencedImageListAttributesThunk(UiCallbackElement *element, u32 attributeMode, u32 attributeValue);
extern void UiWindow_AnimateItemRewardIndicator(void *indicator);
extern s32 Stub_ReturnZero(void *object, s32 value);
s32 UiWindow_HandleItemRewardIndicatorMessage(UiItemRewardIndicatorPrefixView *indicator, UiItemRewardIndicatorMessageView *message)
{
    UiLayoutHeader *layoutHeader;
    UiElement *animatedElement;
    UiTransitionPreset transitionDescriptors;
    u32 layoutResourceAddress;
    switch (message->messageId) {
    case 1:
        layoutResourceAddress = message->initializationWords[0];
        if (indicator == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&indicator->base.elementStorage, layoutResourceAddress, 5, indicator);
        }
        indicator->lifecyclePhase = 3;
        animatedElement = UiElement_FindById(&indicator->base.elementStorage, 0xd);
        indicator->savedElementXByte = animatedElement->x;
        indicator->baseElementYByte = animatedElement->y;
        indicator->verticalMotionPhase = 0;
        indicator->phaseStepCount = 0;
        indicator->textureFrameIndex = 0;
        indicator->textureFrameStepCount = 0;
        UiObj_SetRect(indicator, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionDescriptors = gUiWindowItemRewardIndicatorTransitions;
        UiObj_ConfigureTransitions(indicator, &transitionDescriptors);
        UiObj_ShowTree(indicator);
        break;
    case 5:
        indicator->lifecyclePhase = 4;
        break;
    case 8:
        UiWindow_AnimateItemRewardIndicator(indicator);
        break;
    case 10:
        UiElement_ApplyReferencedImageListAttributesThunk((UiCallbackElement *)UiElement_FindById(&indicator->base.elementStorage, 0), 0, 0);
        break;
    case 6:
        indicator->lifecyclePhase = 6;
        break;
    default:
        return Stub_ReturnZero(indicator, 0);
    }
    return 0;
}
