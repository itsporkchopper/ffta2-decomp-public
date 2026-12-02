#include "types.h"

typedef struct MessageWindowTaskCallbackView { u8 pad[0xc]; void (*yieldCallback)(u32); } MessageWindowTaskCallbackView;
typedef struct MessageWindowCreationParameters {
    u32 sizeMode; u32 verticalAnchorMode; u32 transitionMode; u32 frameStyle; u16 xPlacementOperand; u16 yPlacementOperand; u32 f14; u32 titleSelector; u32 revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 b2 : 1; u32 textAdvanceInputSuppressed : 1; u32 rest : 28;
} MessageWindowCreationParameters;
typedef struct CopiedMessageRecordView { u32 w[4]; } CopiedMessageRecordView;

extern void Msg_CopyRecord(u16 messageId, CopiedMessageRecordView *recordOut);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 Obj_CreateMessageWindow(MessageWindowCreationParameters *windowParameters, CopiedMessageRecordView *textInput);
extern void Obj_RequestOpenById(s32 objectId);
extern u32 Obj_GetStateById(u32 windowId);

u32 Obj_ShowMessageWindowAndWaitOpen(MessageWindowTaskCallbackView *task, u32 messageId, u32 yPlacementOperand)
{
    CopiedMessageRecordView messageRecord;
    MessageWindowCreationParameters windowParameters;
    u32 messageWindow;
    task->yieldCallback(8);
    Msg_CopyRecord(messageId, &messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.openSoundSuppressed = 0;
    windowParameters.closeSoundSuppressed = 0;
    windowParameters.frameStyle = 0;
    windowParameters.revealDelayMode = 1;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.titleSelector = 0;
    windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 1;
    messageWindow = Obj_CreateMessageWindow(&windowParameters, &messageRecord);
    Obj_RequestOpenById(messageWindow);
    for (;;) {
        if (Obj_GetStateById(messageWindow) == 2) break;
        task->yieldCallback(1);
    }
    return messageWindow;
}
