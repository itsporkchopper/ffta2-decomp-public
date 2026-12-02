#include "types.h"

typedef struct {
    s32 sizeMode; s32 verticalAnchorMode; s32 transitionMode; s32 frameStyle; s16 xPlacementOperand; s16 yPlacementOperand; u8 pad14[4];
    s32 titleSelector; s32 revealDelayMode;
    u32 a0 : 1; u32 a1 : 2; u32 a3 : 1; u32 arest : 28;
    u16 messageId; u8 pad26[2];
    u16 pad28a; u16 h2a;
    u16 advanceButtonMask; u16 pad2e;
    u32 choiceCallbacksEnabled : 1; u32 brest : 31;
} UiMessageRequestParametersView;
typedef struct { u8 pad[0xd0]; s32 confirmationRequest; } UiMessageIndexSelectionWindowView;
extern void MI_CpuFill8(void *, s32, s32);
extern void Text_SetPrimaryArgument(s32);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
struct UiRequestOpenStatePrefixView;
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);
extern void Sound_PlayMenuEffect(s32);
extern void UiWindow_SetChildChoiceRequestCurrentSuppressed(s32);

void UiWindow_OpenMessageIndexSelectionPrompt(UiMessageIndexSelectionWindowView *window, s32 selectedMessageIndex, s32 showSelectionConfirmation)
{
    UiMessageRequestParametersView requestParameters;
    MI_CpuFill8(&requestParameters, 0, 0x34);
    *(UiMessageIndexSelectionWindowView **)((u8 *)&requestParameters + 0x28) = window;
    if (showSelectionConfirmation != 0) {
        Text_SetPrimaryArgument(selectedMessageIndex + 0x2ee0);
        requestParameters.messageId = 0x90d0;
        requestParameters.choiceCallbacksEnabled = 1;
    } else {
        requestParameters.messageId = 0xa839;
        requestParameters.advanceButtonMask = 3;
    }
    MI_CpuFill8(&requestParameters, 0, 0x24);
    requestParameters.sizeMode = 1;
    requestParameters.frameStyle = 0;
    requestParameters.titleSelector = 0;
    requestParameters.revealDelayMode = 1;
    requestParameters.xPlacementOperand = 0x7fff;
    requestParameters.yPlacementOperand = 0x7fff;
    requestParameters.verticalAnchorMode = 0;
    requestParameters.transitionMode = 1;
    requestParameters.sizeMode = 1;
    requestParameters.a3 = 1;
    requestParameters.a0 = 1;
    window->confirmationRequest = (s32)UiWindow_CreateMessageRequest((u32)&requestParameters);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)window->confirmationRequest);
    Sound_PlayMenuEffect(1);
    UiWindow_SetChildChoiceRequestCurrentSuppressed(1);
}
