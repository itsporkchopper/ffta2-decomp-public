#include "types.h"
#pragma opt_common_subs off
typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels;
    u16 pad16;
    u32 titleSelector, revealDelayMode;
    u32 g0 : 1;
    u32 closeSoundSuppressed : 1;
    u32 g2 : 1;
    u32 textAdvanceInputSuppressed : 1;
    u32 pad : 28;
    s16 messageId, f26;
    u32 host, f2c;
    u32 d : 2;
    u32 e : 1;
    u32 pad2 : 29;
} MenuWidgetIndexedMessageRequestStorage;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
struct UiRequestOpenStatePrefixView;
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);
extern void UiTextPanel_SetGroupOffset(u32 groupIndex, u32 offsetX, u32 offsetY);
extern void UiTextPanel_Show(u32 horizontalGroupIndex, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern u8 MenuWidget_CalculateMessageRequestWidth(u32 firstMessageId, u32 messageCount);

u32 MenuWidget_CreateIndexedMessageRequest(u8 *host, u32 mode, u16 messageId)
{
    MenuWidgetIndexedMessageRequestStorage requestStorage;
    u32 messageRequest;
    MI_CpuFill8(&requestStorage, 0, 0x34);
    requestStorage.host = (u32)host;
    requestStorage.messageId = messageId;
    MI_CpuFill8(&requestStorage, 0, 0x24);
    requestStorage.revealDelayMode = 1;
    requestStorage.revealDelayMode = 1;
    requestStorage.closeSoundSuppressed = 1;
    requestStorage.frameStyle = 0;
    requestStorage.transitionMode = 1;
    requestStorage.titleSelector = 0;
    requestStorage.sizeMode = 0;
    requestStorage.frameStyle = 0;
    requestStorage.titleSelector = 0;
    requestStorage.revealDelayMode = 1;
    requestStorage.xPlacementOperand = 0x7fff;
    requestStorage.verticalAnchorMode = 2;
    requestStorage.transitionMode = 1;
    requestStorage.sizeMode = 0;
    requestStorage.yPlacementOperand = -24;
    requestStorage.textAdvanceInputSuppressed = 1;
    switch (mode) {
    case 0:
        requestStorage.widthOperandPixels = MenuWidget_CalculateMessageRequestWidth(0xa7f8, 0x41);
        if (requestStorage.widthOperandPixels < 0xf8) {
            requestStorage.widthOperandPixels = 0xf8;
        }
        requestStorage.heightPixels = 0x38;
        break;
    case 1:
        requestStorage.widthOperandPixels = MenuWidget_CalculateMessageRequestWidth(0xa410, 0x48);
        if (requestStorage.widthOperandPixels < 0xf8) {
            requestStorage.widthOperandPixels = 0xf8;
        }
        requestStorage.heightPixels = 0x38;
        break;
    }
    messageRequest = (u32)UiWindow_CreateMessageRequest((u32)&requestStorage);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)messageRequest);
    UiTextPanel_SetGroupOffset(0, 0, 0);
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(0, 0x20, 0x23de, 0);
    return messageRequest;
}
