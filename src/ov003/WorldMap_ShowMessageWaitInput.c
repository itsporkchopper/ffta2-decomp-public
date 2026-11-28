#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(u32 a);
} WorldMapMessageWaitTaskPrefixView;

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
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 textAdvanceInputSuppressed : 1;
} WorldMapMessageWindowCreationParametersView;

extern void Msg_CopyRecord(u16 messageId, void *messageRecordOut);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Obj_CreateMessageWindow(WorldMapMessageWindowCreationParametersView *windowParameters, void *textInput);
extern void Obj_SetWindowFrameColorPreset(u32 windowId, u32 colorPreset);
extern void Obj_RequestOpenById(u32 windowId);
extern s32 Obj_GetStateById(u32 windowId);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *xOut, u8 *yOut);
extern void Obj_CloseAndDestroy(WorldMapMessageWaitTaskPrefixView *taskContext, u32 *windowIdAddress, u32 skipCloseRequest);

void WorldMap_ShowMessageWaitInput(WorldMapMessageWaitTaskPrefixView *taskContext, u32 messageId, s16 yPlacementOperand)
{
    u8 touchX;
    u8 touchY;
    u32 windowId;
    u32 messageRecord[4];
    WorldMapMessageWindowCreationParametersView windowParameters;
    u32 dismissInputBits;
    u32 touchFlags;
    u32 k;

    Msg_CopyRecord((u16)messageId, messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.sizeMode = 1;
    windowParameters.titleSelector = 0;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.revealDelayMode = 1;
    windowParameters.bit0 = 1;
    windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.bit1 = 0;
    windowParameters.frameStyle = 2;
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 1;
    windowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
    Obj_SetWindowFrameColorPreset(windowId, 0);
    Obj_RequestOpenById(windowId);
    k = 1;
    for (;;) {
        if (Obj_GetStateById(windowId) == 2) {
            break;
        }
        taskContext->yieldCallback(k);
    }
    taskContext->yieldCallback(0x1e);
    while (1) {
        dismissInputBits = Pad_GetPressed();
        touchFlags = Touch_GetFlags();
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            if (touchFlags & 2) {
                dismissInputBits = 1;
            }
        }
        if (dismissInputBits & 3) {
            break;
        }
        taskContext->yieldCallback(1);
    }
    Obj_CloseAndDestroy(taskContext, &windowId, 0);
}
