#include "pad.h"

typedef struct MessageWindowTaskCallbackView { u8 pad[0xc]; void (*yieldCallback)(u32); } MessageWindowTaskCallbackView;
typedef struct MessageWindowCreationParameters {
    u32 sizeMode; u32 verticalAnchorMode; u32 transitionMode; u32 frameStyle; u16 xPlacementOperand; u16 yPlacementOperand; u32 f14; u32 titleSelector; u32 revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 b2 : 1; u32 textAdvanceInputSuppressed : 1; u32 b4 : 1; u32 nonChoicePageAdvanceEnabled : 1; u32 backgroundQuadEnabled : 1; u32 rest : 25;
} MessageWindowCreationParameters;
typedef struct CopiedMessageRecordView { u32 messageRecordWords[4]; } CopiedMessageRecordView;

extern void Msg_CopyRecord(u16 messageId, CopiedMessageRecordView *recordOut);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Obj_CreateMessageWindow(MessageWindowCreationParameters *parameters, CopiedMessageRecordView *messageRecord);
extern void Obj_RequestOpenById(s32 objectId);
extern u32 Obj_GetStateById(u32 windowId);
extern void Obj_RequestCloseById(u32 windowId);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *xOut, u8 *yOut);
extern void Touch_ClearFlags(void);
extern void Obj_CloseAndDestroy(MessageWindowTaskCallbackView *task, u32 *windowIdInOut, u32 skipCloseRequest);

void Obj_ShowMessageAndWaitForClose(MessageWindowTaskCallbackView *task, u32 messageId, u32 yPlacementOperand, u32 backgroundQuadEnabled, s32 initialDelayTicks, u32 titleSelector, u32 textControllerAdvanceFlags)
{
    CopiedMessageRecordView messageRecord;
    MessageWindowCreationParameters windowParameters;
    u32 windowId;
    u8 touchX;
    u8 touchY;
    u32 textControllerAdvanceRequested;
    u32 w;
    if (initialDelayTicks > 0) {
        task->yieldCallback(initialDelayTicks);
    }
    Msg_CopyRecord(messageId, &messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.revealDelayMode = 1;
    windowParameters.frameStyle = 0;
    windowParameters.titleSelector = 0;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.openSoundSuppressed = 0;
    windowParameters.closeSoundSuppressed = 0;
    windowParameters.backgroundQuadEnabled = backgroundQuadEnabled;
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 1;
    windowParameters.yPlacementOperand = yPlacementOperand;
    textControllerAdvanceRequested = textControllerAdvanceFlags & 1;
    if (textControllerAdvanceRequested) {
        windowParameters.textAdvanceInputSuppressed = 0;
        windowParameters.nonChoicePageAdvanceEnabled = 1;
    }
    if (titleSelector != 0) windowParameters.titleSelector = titleSelector;
    windowId = Obj_CreateMessageWindow(&windowParameters, &messageRecord);
    Obj_RequestOpenById(windowId);
    if (textControllerAdvanceRequested == 0) {
        for (;;) {
            if (Obj_GetStateById(windowId) == 2) break;
            task->yieldCallback(1);
        }
        for (;;) {
            u32 effectivePressedButtons = Pad_GetPressed();
            u32 touchFlags = Touch_GetFlags();
            if (Touch_GetPos(&touchX, &touchY) != 0 && (touchFlags & 2)) {
                effectivePressedButtons = 1;
                Touch_ClearFlags();
            }
            if ((effectivePressedButtons & 3) != 0) break;
            task->yieldCallback(1);
        }
        Obj_RequestCloseById(windowId);
    }
    Obj_CloseAndDestroy(task, &windowId, 1);
}
