#include "types.h"
typedef struct { u8 p[0xc]; void (*yieldCallback)(u32); } MessagePromptYieldContextView;
typedef struct {
    u32 sizeMode; u32 verticalAnchorMode; u32 transitionMode; u32 frameStyle;
    s16 xPlacementOperand; s16 yPlacementOperand; u32 f14; u32 titleSelector; u32 revealDelayMode;
    u32 openSoundSuppressed : 1; u32 b1 : 2; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 nonChoicePageAdvanceEnabled : 1;
} MessagePromptWindowParametersView;
extern u32 Text_GetPrimaryArgument(void);
extern s32 Text_LoadInlineItemIcon(u16 itemId, u32 iconSlotIndex);
extern u32 Msg_ContainsChoiceControl(u16 messageId);
extern void Msg_CopyRecord(u16 messageId, void *messageRecordOut);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Obj_CreateMessageWindow(MessagePromptWindowParametersView *windowParameters, void *messageRecord);
extern void Obj_RequestOpenById(u32 windowId);
extern u32 Obj_GetStateById(u32 windowId);
extern void Sound_PlayMenuCue(s32 cueSelector);
extern u32 Obj_GetChoiceIndexById(u32 windowId);
extern void Obj_DestroyById(u32 *windowIdAddress);
extern void Obj_RequestCloseById(u32 windowId);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void Text_ReleaseInlineItemIconResources(u32 iconSlotIndex);
u32 Obj_RunDismissibleMessagePrompt(u32 messageId, s32 menuCueSelector, MessagePromptYieldContextView *yieldContext)
{
    u8 messageRecord[0x10];
    MessagePromptWindowParametersView windowParameters;
    u32 windowId;
    u32 promptResult;
    u32 inlineItemIconLoaded, containsChoiceControl, windowState, dismissButtons;
    if (messageId == 0x9098 || messageId == 0x90ce || messageId == 0x90e7) {
        goto c1;
    l1: yieldContext->yieldCallback(1);
    c1: if (Text_LoadInlineItemIcon((u16)Text_GetPrimaryArgument(), 0) == 0) goto l1;
        inlineItemIconLoaded = 1;
    } else {
        inlineItemIconLoaded = 0;
    }
    containsChoiceControl = Msg_ContainsChoiceControl((u16)messageId);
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
    windowParameters.transitionMode = 1;
    windowParameters.openSoundSuppressed = (menuCueSelector >= 0);
    windowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
    Obj_RequestOpenById(windowId);
    do { yieldContext->yieldCallback(1); } while (Obj_GetStateById(windowId) != 3);
    Sound_PlayMenuCue(menuCueSelector);
    promptResult = 1;
    for (;;) {
        yieldContext->yieldCallback(1);
        windowState = Obj_GetStateById(windowId);
        if (containsChoiceControl == 0) {
            dismissButtons = Pad_GetPressed();
            if (Touch_GetFlags() & 2) dismissButtons = 1;
        } else {
            dismissButtons = 0;
        }
        if ((dismissButtons & 3) != 0 || windowState == 9 || windowState == 7) break;
    }
    if (windowState == 7) {
        promptResult = Obj_GetChoiceIndexById(windowId);
    } else if (windowState == 9) {
        promptResult = 0xfe;
    } else {
        promptResult = 0xff;
        Obj_RequestCloseById(windowId);
    }
    do { yieldContext->yieldCallback(1); } while (Obj_GetStateById(windowId) != 5);
    yieldContext->yieldCallback(1);
    Obj_DestroyById(&windowId);
    yieldContext->yieldCallback(1);
    if (inlineItemIconLoaded != 0) Text_ReleaseInlineItemIconResources(0);
    return promptResult;
}
