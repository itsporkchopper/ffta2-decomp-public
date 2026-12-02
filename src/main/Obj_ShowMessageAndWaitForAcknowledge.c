#include "pad.h"

typedef struct MessageWindowTaskCallbackView { u8 pad[0xc]; void (*yieldCallback)(u32); } MessageWindowTaskCallbackView;

extern u32 Obj_ShowMessageWindowAndWaitOpen(MessageWindowTaskCallbackView *task, u32 messageId, u32 yPlacementOperand);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void Obj_CloseAndDestroy(MessageWindowTaskCallbackView *task, u32 *windowIdInOut, u32 skipCloseRequest);

void Obj_ShowMessageAndWaitForAcknowledge(MessageWindowTaskCallbackView *task, u32 messageId, u32 yPlacementOperand)
{
    u32 windowId;
    u8 touchX;
    u8 touchY;
    u32 effectivePressedButtons;
    windowId = Obj_ShowMessageWindowAndWaitOpen(task, messageId, yPlacementOperand);
    for (;;) {
        effectivePressedButtons = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) effectivePressedButtons = 1;
        }
        if ((effectivePressedButtons & 3) != 0) break;
        task->yieldCallback(1);
    }
    Obj_CloseAndDestroy(task, &windowId, 0);
}
