#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x58]; u8 lifecyclePhase; u8 pad7d[3]; u8 savedElementXByte; u8 baseElementYByte; u8 verticalMotionPhase; u8 phaseStepCount; u8 textureFrameIndex; u8 textureFrameStepCount; } UiItemRewardIndicatorPrefixView;
typedef struct { u32 messageId; u32 *initializationWords; } UiItemRewardIndicatorMessageView;
typedef struct { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } UiItemRewardIndicatorLayoutHeaderPrefixView;
typedef struct { s16 pad[6]; s16 xPosition; s16 yPosition; } UiItemRewardIndicatorElementPositionPrefixView;
typedef struct { u16 a, b; } Pt;
typedef struct { Pt p[4]; } UiItemRewardIndicatorTransitionDataView;
extern UiItemRewardIndicatorTransitionDataView gUiWindowItemRewardIndicatorTransitions;
extern UiItemRewardIndicatorLayoutHeaderPrefixView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern UiItemRewardIndicatorElementPositionPrefixView *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *transitionDescriptors);
extern void UiObj_ShowTree(void *object);
extern void UiElement_ApplyReferencedImageListAttributesThunk(void *referenceElement, s32 attributeMode, s32 attributeValue);
extern void UiWindow_AnimateItemRewardIndicator(void *indicator);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleItemRewardIndicatorMessage(UiItemRewardIndicatorPrefixView *indicator, UiItemRewardIndicatorMessageView *message)
{
    UiItemRewardIndicatorLayoutHeaderPrefixView *layoutHeader;
    UiItemRewardIndicatorElementPositionPrefixView *animatedElement;
    UiItemRewardIndicatorTransitionDataView transitionDescriptors;
    u32 layoutResourceAddress;
    switch (message->messageId) {
    case 1:
        layoutResourceAddress = message->initializationWords[0];
        if (indicator == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(indicator->b24, layoutResourceAddress, 5, indicator);
        }
        indicator->lifecyclePhase = 3;
        animatedElement = UiElement_FindById(indicator->b24, 0xd);
        indicator->savedElementXByte = animatedElement->xPosition;
        indicator->baseElementYByte = animatedElement->yPosition;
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
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(indicator->b24, 0), 0, 0);
        break;
    case 6:
        indicator->lifecyclePhase = 6;
        break;
    default:
        Stub_ReturnZero(indicator, 0);
        return;
    }
    return 0;
}
