#include "pad.h"

typedef struct { u8 p[0xc]; void (*waitCallback)(s32); } SaveWriteTask;

extern s32 SaveWrite_ShowMessageWindow(SaveWriteTask *self, u32 messageId, s16 yPlacementOperand);

extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void Obj_CloseAndDestroy(SaveWriteTask *self, s32 *windowIdAddress, s32 flag);

void SaveWrite_ShowMessageWaitInput(SaveWriteTask *self, u32 messageId, s16 w)
{
    s32 messageWindow;
    u8 touchX;
    u8 touchY;
    u32 pressedKeys;
    messageWindow = SaveWrite_ShowMessageWindow(self, messageId, w);
    for (;;) {
        pressedKeys = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) pressedKeys = 1;
        }
        if (pressedKeys & 3) break;
        self->waitCallback(1);
    }
    Obj_CloseAndDestroy(self, &messageWindow, 0);
}
