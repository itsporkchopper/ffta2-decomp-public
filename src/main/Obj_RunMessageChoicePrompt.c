#include "types.h"

typedef struct MessageChoicePromptTaskView { u8 pad[0xc]; void (*yieldCallback)(u32); } MessageChoicePromptTaskView;
typedef struct MessageChoicePromptParameters {
    u32 sizeMode; u32 verticalAnchorMode; u32 transitionMode; u32 frameStyle; u16 xPlacementOperand; u16 yPlacementOperand; u32 f14; u32 titleSelector; u32 revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 b2 : 1; u32 textAdvanceInputSuppressed : 1; u32 rest : 28;
} MessageChoicePromptParameters;
typedef struct MessageChoicePromptRecordView { u32 messageRecordWords[4]; } MessageChoicePromptRecordView;

extern void Msg_CopyRecord(u16 messageId, MessageChoicePromptRecordView *recordOut);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Obj_CreateMessageWindow(MessageChoicePromptParameters *windowParameters, MessageChoicePromptRecordView *messageRecord);
extern void Obj_RequestOpenById(s32 objectId);
extern u32 Obj_GetStateById(u32 windowId);
extern u32 Obj_GetChoiceIndexById(u32 windowId);
extern void Obj_RequestCloseById(u32 windowId);
extern void Sound_PlayMenuEffect(u32 menuEffectId);
extern void Obj_DestroyById(u32 *windowIdInOut);

s32 Obj_RunMessageChoicePrompt(MessageChoicePromptTaskView *task, u16 messageId)
{
    MessageChoicePromptRecordView messageRecord;
    MessageChoicePromptParameters windowParameters;
    u32 windowId;
    s32 choiceResult = 0;
    s32 keepRunning = 1;
    MI_CpuFill8(&messageRecord, 0, 0x10);
    Msg_CopyRecord(messageId, &messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.revealDelayMode = 1;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.sizeMode = 1;
    windowParameters.closeSoundSuppressed = 1;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.openSoundSuppressed = 1;
    windowParameters.transitionMode = 1;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.frameStyle = 0;
    windowParameters.titleSelector = 0;
    windowParameters.yPlacementOperand = 0x20;
    windowId = Obj_CreateMessageWindow(&windowParameters, &messageRecord);
    Obj_RequestOpenById(windowId);
    goto cond;
body:
    {
        switch (Obj_GetStateById(windowId)) {
        case 7:
            choiceResult = Obj_GetChoiceIndexById(windowId);
            Obj_RequestCloseById(windowId);
            break;
        case 9:
            choiceResult = 2;
            Obj_RequestCloseById(windowId);
            break;
        case 2:
            Sound_PlayMenuEffect(0xb);
            break;
        case 5:
            Obj_DestroyById(&windowId);
            break;
        case 6:
            if (choiceResult != 0) return choiceResult;
            keepRunning = 0;
            break;
        }
        task->yieldCallback(1);
    }
cond:
    if (keepRunning != 0) goto body;
    return 0;
}
