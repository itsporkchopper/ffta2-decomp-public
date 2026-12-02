#include "pad.h"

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
} MessageWindowCreationParameters;

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } MessageWindowTaskCallbackView;

extern void Msg_CopyRecord(u16 messageId, CopiedMessageRecordView *recordOut);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(MessageWindowCreationParameters *windowParameters, CopiedMessageRecordView *textInput);
extern void Obj_SetWindowFrameColorPreset(u32 objectId, s32 i);
extern void Obj_RequestOpenById(u32 objectId);
extern s32 Obj_GetStateById(u32 windowId);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void Obj_CloseAndDestroy(void *self, u32 *windowIdAddress, s32 flag);

void Auction_ShowMessageAndWaitForInput(MessageWindowTaskCallbackView *task, s32 messageId)
{
    CopiedMessageRecordView messageRecord;
    MessageWindowCreationParameters windowParameters;
    u32 windowId;
    u8 touchPositionBytes[2];
    u32 dismissInputMask;

    Msg_CopyRecord((u16)messageId, &messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.f0 = 0;
    windowParameters.f1 = 0;
    windowParameters.revealDelayMode = 1;
    windowParameters.titleSelector = 0;
    windowParameters.revealDelayMode = 1;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.yPlacementOperand = 0x7fff;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.frameStyle = 2;
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 1;
    windowId = Obj_CreateMessageWindow(&windowParameters, &messageRecord);
    Obj_SetWindowFrameColorPreset(windowId, 0);
    Obj_RequestOpenById(windowId);
    {
        s32 k = 1;
        for (;;) {
            if (Obj_GetStateById(windowId) == 2) break;
            task->yieldCallback(k);
        }
    }
    task->yieldCallback(0x1e);
    {
        s32 y = 1;
        s32 z = y;
        for (;;) {
            dismissInputMask = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (Touch_GetPos(&touchPositionBytes[1], &touchPositionBytes[0])) dismissInputMask = y;
            }
            if (dismissInputMask & 3) break;
            task->yieldCallback(z);
        }
    }
    Obj_CloseAndDestroy(task, &windowId, 0);
}
