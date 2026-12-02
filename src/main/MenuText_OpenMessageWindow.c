#include "types.h"

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u32 f14;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 openSoundSuppressed : 1;
    u32 b1 : 2;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 pageAdvanceEnabled : 1;
    u32 screenOverlayEnabled : 1;
    u32 b7 : 1;
    u32 cancelButtonAdvancesText : 1;
} MessageWindowParametersView;

typedef struct { u32 w[4]; } MessageRecordView;

extern void MI_CpuFill8(void *, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void Msg_CopyRecord(u32, void *);
extern u32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(s32 objectId);

u32 MenuText_OpenMessageWindow(u32 messageId, u32 b, s32 soundControl, u32 titleSelector)
{
    MessageWindowParametersView windowParams;
    MessageRecordView messageRecord;
    u32 messageObjectId;
    MI_CpuFill8(&windowParams, 0, 0x24);
    windowParams.sizeMode = 1;
    windowParams.verticalAnchorMode = 0;
    windowParams.frameStyle = 0;
    windowParams.revealDelayMode = 1;
    windowParams.xPlacementOperand = 0x7fff;
    windowParams.yPlacementOperand = 0x7fff;
    windowParams.sizeMode = 1;
    windowParams.transitionMode = 1;
    windowParams.b3 = 1;
    windowParams.b3 = 0;
    windowParams.pageAdvanceEnabled = 1;
    windowParams.screenOverlayEnabled = 0;
    windowParams.cancelButtonAdvancesText = 1;
    windowParams.titleSelector = titleSelector;
    if (soundControl != 0) {
        windowParams.openSoundSuppressed = 1;
        if (soundControl > 0) Sound_PlayMenuEffect(soundControl);
    }
    Msg_CopyRecord((u16)messageId, &messageRecord);
    messageObjectId = Obj_CreateMessageWindow(&windowParams, &messageRecord);
    Obj_RequestOpenById(messageObjectId);
    return messageObjectId;
}
