#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x58]; u8 lifecyclePhase; } UiEntryResultsMessageChildPrefixView;
typedef struct { u32 messageId; u32 *initializationParameters; } UiEntryResultsMessageChildMessagePrefixView;
typedef struct { u8 pad[4]; s16 xPosition; s16 yPosition; u16 width; u16 height; } UiEntryResultsMessageChildLayoutRectView;
extern UiEntryResultsMessageChildLayoutRectView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern void *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 c);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ShowTree(void *object);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryResultsMessageChild(UiEntryResultsMessageChildPrefixView *messageChild, UiEntryResultsMessageChildMessagePrefixView *message)
{
    UiEntryResultsMessageChildLayoutRectView *layoutRect;
    u32 layoutResourceAddress;
    switch (message->messageId) {
    case 1:
        layoutResourceAddress = message->initializationParameters[0];
        if (messageChild == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(messageChild->b24, layoutResourceAddress, 3, messageChild);
        }
        UiText_SetMessage(UiElement_FindById(messageChild->b24, 7), 0xaff9, 0);
        messageChild->lifecyclePhase = 3;
        UiObj_SetRect(messageChild, layoutRect->xPosition, layoutRect->yPosition, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(messageChild);
        break;
    case 5:
        messageChild->lifecyclePhase = 4;
        break;
    case 6:
        messageChild->lifecyclePhase = 6;
        break;
    default:
        Stub_ReturnZero(messageChild, 0);
        return;
    }
    return 0;
}
