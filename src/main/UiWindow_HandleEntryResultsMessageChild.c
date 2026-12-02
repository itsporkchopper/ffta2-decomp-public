#include "ui_object.h"
typedef struct {
    UiObj base; u8 lifecyclePhase;
} UiEntryResultsMessageChildPrefixView;
typedef struct { u32 messageId; u32 *initializationParameters; } UiEntryResultsMessageChildMessagePrefixView;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern void *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 c);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ShowTree(void *object);
extern s32 Stub_ReturnZero(void *object, s32 value);
s32 UiWindow_HandleEntryResultsMessageChild(UiEntryResultsMessageChildPrefixView *messageChild, UiEntryResultsMessageChildMessagePrefixView *message)
{
    UiLayoutHeader *layoutRect;
    u32 layoutResourceAddress;
    switch (message->messageId) {
    case 1:
        layoutResourceAddress = message->initializationParameters[0];
        if (messageChild == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&messageChild->base.elementStorage, layoutResourceAddress, 3, messageChild);
        }
        UiText_SetMessage(UiElement_FindById(&messageChild->base.elementStorage, 7), 0xaff9, 0);
        messageChild->lifecyclePhase = 3;
        UiObj_SetRect(messageChild, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(messageChild);
        break;
    case 5:
        messageChild->lifecyclePhase = 4;
        break;
    case 6:
        messageChild->lifecyclePhase = 6;
        break;
    default:
        return Stub_ReturnZero(messageChild, 0);
    }
    return 0;
}
