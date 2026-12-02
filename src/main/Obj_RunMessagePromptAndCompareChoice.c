#include "types.h"

typedef struct ChoicePromptTaskCallbackView { u8 pad[0xc]; void (*yieldCallback)(u32); } ChoicePromptTaskCallbackView;
typedef struct ChoicePromptWindowParametersView {
    u32 sizeMode; u32 verticalAnchorMode; u32 transitionMode; u32 frameStyle; u16 xPlacementOperand; u16 yPlacementOperand; u32 f14; u32 titleSelector; u32 revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 b2 : 1; u32 textAdvanceInputSuppressed : 1; u32 b4 : 2; u32 backgroundQuadEnabled : 1; u32 rest : 25;
} ChoicePromptWindowParametersView;
typedef struct ChoicePromptMessageRecordView { u32 messageRecordWords[4]; } ChoicePromptMessageRecordView;

extern void Msg_CopyRecord(u16 messageId, ChoicePromptMessageRecordView *recordOut);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Obj_CreateMessageWindow(ChoicePromptWindowParametersView *windowParameters, ChoicePromptMessageRecordView *messageRecord);
extern void Obj_RequestOpenById(s32 objectId);
extern u32 Obj_GetStateById(u32 windowId);
extern u32 Obj_GetChoiceIndexById(u32 windowId);
extern u32 Obj_GetWindowChoiceIndexById(u32 windowId);
extern void Obj_CloseAndDestroy(ChoicePromptTaskCallbackView *task, u32 *windowIdInOut, u32 skipCloseRequest);

BOOL Obj_RunMessagePromptAndCompareChoice(ChoicePromptTaskCallbackView *task, u32 messageId, s32 yPlacementOperand, s32 useFramelessStyle, u32 backgroundQuadEnabled, u32 openSoundSuppressionFlags)
{
    ChoicePromptMessageRecordView messageRecord;
    ChoicePromptWindowParametersView windowParameters;
    u32 windowId;
    BOOL comparisonResult;
    Msg_CopyRecord(messageId, &messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.transitionMode = 0;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.revealDelayMode = 1;
    windowParameters.frameStyle = 0;
    windowParameters.titleSelector = 0;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.sizeMode = 1;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.openSoundSuppressed = (openSoundSuppressionFlags & 1) != 0;
    windowParameters.titleSelector = 0;
    windowParameters.transitionMode = 1;
    windowParameters.closeSoundSuppressed = 0;
    windowParameters.backgroundQuadEnabled = backgroundQuadEnabled;
    if (useFramelessStyle != 0) windowParameters.frameStyle = 1;
    windowId = Obj_CreateMessageWindow(&windowParameters, &messageRecord);
    Obj_RequestOpenById(windowId);
    comparisonResult = 1;
    for (;;) {
        if (Obj_GetStateById(windowId) == 7) {
            comparisonResult = Obj_GetChoiceIndexById(windowId);
            if (comparisonResult == Obj_GetWindowChoiceIndexById(windowId)) comparisonResult = 0; else comparisonResult = 1;
            break;
        }
        if (Obj_GetStateById(windowId) == 9) {
            comparisonResult = 1;
            break;
        }
        task->yieldCallback(comparisonResult);
    }
    Obj_CloseAndDestroy(task, &windowId, 1);
    return comparisonResult;
}
