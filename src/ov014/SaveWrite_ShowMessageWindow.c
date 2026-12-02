#include "types.h"

typedef struct {
    s32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    s32 f14, titleSelector, revealDelayMode;
    u32 openSoundSuppressed : 1;
    u32 closeSoundSuppressed : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} MessageWindowParameters;
typedef struct { u8 p[0xc]; void (*waitCallback)(s32); } SaveWriteTask;

extern void Msg_CopyRecord(u16 messageId, void *recordOut);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Obj_CreateMessageWindow(MessageWindowParameters *windowParameters, void *textInput);
extern void Obj_RequestOpenById(s32 objectId);
extern s32 Obj_GetStateById(s32 windowId);

s32 SaveWrite_ShowMessageWindow(SaveWriteTask *self, u32 messageId, s16 yPlacementOperand)
{
    u8 messageRecord[0x10];
    MessageWindowParameters windowParameters;
    s32 messageWindow;
    self->waitCallback(8);
    Msg_CopyRecord(messageId, messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.sizeMode = 1;
    windowParameters.b3 = 1;
    windowParameters.revealDelayMode = 1;
    windowParameters.frameStyle = 0;
    windowParameters.openSoundSuppressed = 0;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.sizeMode = 1;
    windowParameters.titleSelector = 0;
    windowParameters.closeSoundSuppressed = 0;
    windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.transitionMode = 1;
    messageWindow = Obj_CreateMessageWindow(&windowParameters, messageRecord);
    Obj_RequestOpenById(messageWindow);
    for (;;) {
        if (Obj_GetStateById(messageWindow) == 2) break;
        self->waitCallback(1);
    }
    return messageWindow;
}
