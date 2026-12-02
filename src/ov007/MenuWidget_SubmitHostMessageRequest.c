#include "menu_widget_kinds.h"
typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u32 f14, titleSelector, revealDelayMode;
    u32 a : 3;
    u32 textAdvanceInputSuppressed : 1;
    u32 x : 1;
    u32 pageAdvanceEnabled : 1;
    u32 c2 : 1;
    u32 pad : 25;
    s16 messageId, f26;
    u32 host, f2c;
    u32 d : 2;
    u32 e : 1;
    u32 pad2 : 29;
} MenuWidgetHostMessageRequestStorage;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
struct UiRequestOpenStatePrefixView;
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);
void MenuWidget_SubmitHostMessageRequest(MenuWidgetMessageRequestHost *host, u16 messageId)
{
    MenuWidgetHostMessageRequestStorage requestStorage;
    MI_CpuFill8(&requestStorage, 0, 0x34);
    requestStorage.host = (u32)host;
    requestStorage.messageId = messageId;
    requestStorage.e = 1;
    MI_CpuFill8(&requestStorage, 0, 0x24);
    requestStorage.sizeMode = 1;
    requestStorage.verticalAnchorMode = 0;
    requestStorage.frameStyle = 0;
    requestStorage.revealDelayMode = 1;
    requestStorage.xPlacementOperand = 0x7fff;
    requestStorage.yPlacementOperand = 0x7fff;
    requestStorage.transitionMode = 1;
    requestStorage.sizeMode = 1;
    requestStorage.textAdvanceInputSuppressed = 1;
    requestStorage.textAdvanceInputSuppressed = 0;
    requestStorage.pageAdvanceEnabled = 1;
    requestStorage.c2 = 1;
    requestStorage.titleSelector = 0;
    host->messageRequest = (u32)UiWindow_CreateMessageRequest((u32)&requestStorage);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)host->messageRequest);
}
