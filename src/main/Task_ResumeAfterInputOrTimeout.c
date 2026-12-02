#include "task_scheduler.h"

#include "pad.h"

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(s32 hitRects, u32 x, u32 y, u32 d);
void Task_ResumeAfterInputOrTimeout(TaskRecord *task)
{
    TaskInputWaitState *waitState = task->context;
    u32 pressedKeys;
    u16 i = 0;
    u8 touchX, touchY;
    goto cond;
body:
    task->yieldCallback(1);
    pressedKeys = Pad_GetPressed();
    if (pressedKeys == 0 && waitState->hitRects != 0 && (Touch_GetFlags() & 2) && Touch_GetPos(&touchX, &touchY) != 0) {
        if (HitRects_FindAt((s32)waitState->hitRects, touchX, touchY, 0x10) >= 0) pressedKeys = waitState->buttonMask;
    }
    if (pressedKeys & waitState->buttonMask) goto done;
    i++;
cond:
    if (i < waitState->timeoutFrames) goto body;
done:
    Task_Resume(waitState->waitingTask);
}
