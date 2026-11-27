#include "types.h"

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 fl;
} C;

typedef struct { u32 pad[3]; void (*yieldCallback)(int); } O;
extern void Msg_CopyRecord(u32, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(C *, void *);
extern void Obj_RequestOpenById(int);
extern int Obj_GetStateById(int);
extern int Obj_GetChoiceIndexById(int);
extern int Obj_GetWindowChoiceIndexById(int);
extern void Obj_CloseAndDestroy(O *, int *, int);

int Auction_ShowChoiceMessage(O *task, u32 id, u32 val)
{
    int windowId;
    u8 messageRecord[16];
    C windowConfig;
    int r;
    Msg_CopyRecord((u16)id, messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.w7 = 1;
    windowConfig.fl |= 8;
    windowConfig.w3 = 0;
    windowConfig.w7 = 1;
    windowConfig.h4 = 0x8000 - 1;
    windowConfig.fl &= ~1;
    windowConfig.fl &= ~2;
    windowConfig.fl |= 0x10;
    windowConfig.h5 = val;
    windowConfig.fl &= ~0x40;
    windowConfig.w1 = 0;
    windowConfig.w0 = 1;
    windowConfig.w6 = 0;
    windowConfig.w2 = 1;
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
