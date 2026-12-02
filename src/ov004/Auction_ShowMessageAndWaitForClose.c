#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} CopiedMessageRecordView;

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    u16 xPlacementOperand;
    u16 yPlacementOperand;
    u32 pad;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 textAdvanceInputSuppressed : 1;
    u32 f4 : 1;
    u32 nonChoicePageAdvanceEnabled : 1;
} MessageWindowCreationParameters;

extern void Msg_CopyRecord(u16 messageId, CopiedMessageRecordView *recordOut);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(MessageWindowCreationParameters *windowParameters, CopiedMessageRecordView *textInput);
extern void Obj_SetWindowFrameColorPreset(u32 objectId, s32 i);
extern void Obj_RequestOpenById(u32 objectId);
extern void Obj_CloseAndDestroy(void *self, u32 *windowIdAddress, s32 flag);
#pragma opt_propagation off

void Auction_ShowMessageAndWaitForClose(void *task, s32 messageId, s32 yPlacementOperand)
{
    CopiedMessageRecordView messageRecord;
    MessageWindowCreationParameters windowParameters;
    u32 windowId;
    s32 k;

    Msg_CopyRecord((u16)messageId, &messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 0;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.revealDelayMode = 1;
    windowParameters.frameStyle = 0;
    windowParameters.titleSelector = 0;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.yPlacementOperand = 0x7fff;
    if (yPlacementOperand != -999) windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.f0 = 0;
    windowParameters.f1 = 0;
    windowParameters.textAdvanceInputSuppressed = 0;
    k = 1;
    windowParameters.sizeMode = k;
    windowParameters.frameStyle = 2;
    windowParameters.transitionMode = k;
    windowParameters.nonChoicePageAdvanceEnabled = 1;
    windowId = Obj_CreateMessageWindow(&windowParameters, &messageRecord);
    Obj_SetWindowFrameColorPreset(windowId, 0);
    Obj_RequestOpenById(windowId);
    Obj_CloseAndDestroy(task, &windowId, k);
}
