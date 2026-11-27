#include "types.h"
typedef struct { u8 p[0xc]; void (*yieldCallback)(u32); } MessagePromptYieldContextView;
typedef struct {
    u32 sizeMode; u32 verticalAnchorMode; u32 transitionMode; u32 frameStyle;
    s16 xPlacementOperand; s16 yPlacementOperand; u32 f14; u32 titleSelector; u32 revealDelayMode;
    u32 openSoundSuppressed : 1; u32 b1 : 2; u32 textAdvanceInputSuppressed : 1; u32 b4 : 1; u32 nonChoicePageAdvanceEnabled : 1;
} MessagePromptWindowParametersView;
extern u32 Msg_ContainsChoiceControl(u16 messageId);
extern void Msg_CopyRecord(u16 messageId, void *messageRecordOut);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Obj_CreateMessageWindow(MessagePromptWindowParametersView *windowParameters, void *messageRecord);
extern void Obj_RequestOpenById(u32 windowId);
extern u32 Obj_GetStateById(u32 windowId);
extern void Sound_PlayMenuCue(s32 cueSelector);
extern u32 Obj_GetChoiceIndexById(u32 windowId);
extern void Obj_DestroyById(u32 *windowIdAddress);
u32 Obj_RunMessagePromptUntilClosed(u32 messageId, s32 menuCueSelector, s32 c, MessagePromptYieldContextView *yieldContext)
{
    u8 messageRecord[0x10];
    MessagePromptWindowParametersView windowParameters;
    u32 windowId;
    u32 promptResult;
    u32 pollingActive;
    Msg_ContainsChoiceControl((u16)messageId);
    Msg_CopyRecord((u16)messageId, messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.titleSelector = 0;
    windowParameters.revealDelayMode = 1;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.sizeMode = 1;
    windowParameters.frameStyle = 0;
    windowParameters.yPlacementOperand = 0x40;
    windowParameters.textAdvanceInputSuppressed = 0;
    windowParameters.transitionMode = 1;
    windowParameters.nonChoicePageAdvanceEnabled = 1;
    windowParameters.openSoundSuppressed = (menuCueSelector >= 0);
    if (c != 0) windowParameters.titleSelector = 0;
    windowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
    Obj_RequestOpenById(windowId);
    do { yieldContext->yieldCallback(1); } while (Obj_GetStateById(windowId) != 3);
    promptResult = 1;
    Sound_PlayMenuCue(menuCueSelector);
    pollingActive = promptResult;
    for (;;) {
        yieldContext->yieldCallback(1);
        switch (Obj_GetStateById(windowId)) {
        case 7: promptResult = Obj_GetChoiceIndexById(windowId); break;
        case 9: promptResult = 0xfe; break;
        case 5: Obj_DestroyById(&windowId); break;
        case 6: pollingActive = 0; break;
        default: break;
        }
        if (pollingActive == 0) break;
    }
    yieldContext->yieldCallback(1);
    return promptResult;
}
