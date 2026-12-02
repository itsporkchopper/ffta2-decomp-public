#include "types.h"

typedef struct TaskCallbackView { u8 pad[0xc]; void (*yieldCallback)(u32); } TaskCallbackView;
extern void Obj_RequestCloseById(u32 windowId);
extern u32 Obj_GetStateById(u32 windowId);
extern void Obj_DestroyById(u32 *objectIdInOut);

void Obj_CloseAndDestroy(TaskCallbackView *task, u32 *windowIdAddress, s32 flag)
{
    if (flag == 0) {
        Obj_RequestCloseById(*windowIdAddress);
    }
    for (;;) {
        if (Obj_GetStateById(*windowIdAddress) == 5) break;
        task->yieldCallback(1);
    }
    Obj_DestroyById(windowIdAddress);
}
