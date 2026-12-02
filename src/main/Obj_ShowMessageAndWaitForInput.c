#include "pad.h"

typedef struct {
    s32 sizeMode;
    s32 verticalAnchorMode;
    s32 transitionMode;
    s32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u8 widthOperandPixels;
    u8 heightPixels;
    s32 titleSelector;
    s32 revealDelayMode;
    u32 openSoundSuppressed : 1;
    u32 closeSoundSuppressed : 1;
    u32 b2 : 1;
    u32 textAdvanceInputSuppressed : 1;
} MessageWindowCreationParameters;

extern void Msg_CopyRecord(u32, void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Obj_CreateMessageWindow(MessageWindowCreationParameters *, void *);
extern void Obj_RequestOpenById(s32 objectId);
extern s32 Obj_GetStateById(s32);


extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern void Obj_CloseAndDestroy(u8 *, s32 *, s32);

typedef struct {
    u8 touchPositionBytes[2];
    u8 pad[2];
    s32 windowId;
    MessageWindowCreationParameters windowParameters;
    u8 messageRecord[16];
} MessageWindowWaitWorkspace;

void Obj_ShowMessageAndWaitForInput(u8 *taskContext, s32 messageId, s16 yPlacementOperand)
{
    MessageWindowWaitWorkspace messageWindowWorkspace;
    s32 dismissInputMask;
    s32 windowId;

    Msg_CopyRecord((u16)messageId, messageWindowWorkspace.messageRecord);
    MI_CpuFill8(&messageWindowWorkspace.windowParameters, 0, 0x24);
    messageWindowWorkspace.windowParameters.sizeMode = 1;
    messageWindowWorkspace.windowParameters.textAdvanceInputSuppressed = 1;
    messageWindowWorkspace.windowParameters.frameStyle = 0;
    messageWindowWorkspace.windowParameters.xPlacementOperand = 0x7fff;
    messageWindowWorkspace.windowParameters.yPlacementOperand = yPlacementOperand;
    messageWindowWorkspace.windowParameters.frameStyle = 0;
    messageWindowWorkspace.windowParameters.openSoundSuppressed = 1;
    messageWindowWorkspace.windowParameters.closeSoundSuppressed = 0;
    messageWindowWorkspace.windowParameters.revealDelayMode = 1;
    messageWindowWorkspace.windowParameters.verticalAnchorMode = 0;
    messageWindowWorkspace.windowParameters.sizeMode = 1;
    messageWindowWorkspace.windowParameters.widthOperandPixels = 0;
    messageWindowWorkspace.windowParameters.heightPixels = 0;
    messageWindowWorkspace.windowParameters.titleSelector = 0;
    messageWindowWorkspace.windowParameters.transitionMode = 1;
    windowId = Obj_CreateMessageWindow(&messageWindowWorkspace.windowParameters, messageWindowWorkspace.messageRecord);
    messageWindowWorkspace.windowId = windowId;
    Obj_RequestOpenById(windowId);
    for (;;) {
        if (Obj_GetStateById(messageWindowWorkspace.windowId) == 2) break;
        (*(void (**)(s32))(taskContext + 0xc))(1);
    }
    Pad_ClearPressed();
    for (;;) {
        dismissInputMask = Pad_GetPressed();
        if ((Touch_GetFlags() & 2) != 0) {
            if (Touch_GetPos(&messageWindowWorkspace.touchPositionBytes[1], &messageWindowWorkspace.touchPositionBytes[0]) != 0) dismissInputMask = 1;
        }
        if ((dismissInputMask & 3) != 0) break;
        (*(void (**)(s32))(taskContext + 0xc))(1);
    }
    Obj_CloseAndDestroy(taskContext, &messageWindowWorkspace.windowId, 0);
}
