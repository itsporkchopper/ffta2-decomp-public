#include "types.h"

typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    u16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels;
    u16 pad;
    u32 titleSelector, revealDelayMode;
    u32 creationControlBits;
} MessageWindowCreationParameters;

typedef struct { u32 pad[3]; void (*yieldCallback)(int); } MessageWindowTaskCallbackView;
extern void Msg_CopyRecord(u32, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(MessageWindowCreationParameters *, void *);
extern void Obj_RequestOpenById(int);
extern int Obj_GetStateById(int);
extern int Obj_GetChoiceIndexById(int);
extern int Obj_GetWindowChoiceIndexById(int);
extern void Obj_CloseAndDestroy(MessageWindowTaskCallbackView *, int *, int);

int Auction_ShowChoiceMessage(MessageWindowTaskCallbackView *task, u32 messageId, u32 yPlacementOperand)
{
    int windowId;
    u8 messageRecord[16];
    MessageWindowCreationParameters windowConfig;
    int r;
    Msg_CopyRecord((u16)messageId, messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.revealDelayMode = 1;
    windowConfig.creationControlBits |= 8;
    windowConfig.frameStyle = 0;
    windowConfig.revealDelayMode = 1;
    windowConfig.xPlacementOperand = 0x8000 - 1;
    windowConfig.creationControlBits &= ~1;
    windowConfig.creationControlBits &= ~2;
    windowConfig.creationControlBits |= 0x10;
    windowConfig.yPlacementOperand = yPlacementOperand;
    windowConfig.creationControlBits &= ~0x40;
    windowConfig.verticalAnchorMode = 0;
    windowConfig.sizeMode = 1;
    windowConfig.titleSelector = 0;
    windowConfig.transitionMode = 1;
    windowId = Obj_CreateMessageWindow(&windowConfig, messageRecord);
    Obj_RequestOpenById(windowId);
    for (;;) {
        if (Obj_GetStateById(windowId) == 7) break;
        task->yieldCallback(1);
    }
    r = Obj_GetChoiceIndexById(windowId);
    r = (r != Obj_GetWindowChoiceIndexById(windowId)) ? 1 : 0;
    Obj_CloseAndDestroy(task, &windowId, 1);
    return r;
}
