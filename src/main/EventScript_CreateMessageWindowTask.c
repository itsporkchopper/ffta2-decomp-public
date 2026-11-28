#include "types.h"
typedef struct { u8 pad[8]; u32 windowId; u8 pad2[1]; u8 taskState; u8 pad3[2]; u16 messageIndex; u8 f12, titleSelectorCode, yPlacementOffset, f15, scaleTransitionEnabled, f17, textAdvanceInputSuppressed, pad4, choiceCancellationDisabled; } O;
typedef struct { u8 pad[8]; O *taskContext; } R;
typedef struct { s16 *p; } Q;
extern R *EventScript_CreateTask(u32 contextByteCount, void *entryPoint, s32 taskId, u32 *parentContext);
extern void EventScript_UpdateMessageWindowTask(void);
R *EventScript_CreateMessageWindowTask(u32 *eventContext, u8 *command)
{
    R *task = EventScript_CreateTask(0x1c, EventScript_UpdateMessageWindowTask, *(s16 *)eventContext[1], eventContext);
    O *messageWindowContext = task->taskContext;
    messageWindowContext->taskState = 0;
    messageWindowContext->messageIndex = command[2] | (command[3] << 8);
    messageWindowContext->f12 = command[4] & 3;
    messageWindowContext->choiceCancellationDisabled = (command[4] >> 3) & 1;
    messageWindowContext->scaleTransitionEnabled = (command[4] >> 4) & 1;
    messageWindowContext->f17 = (command[4] >> 5) & 1;
    messageWindowContext->f15 = (command[4] >> 6) & 1;
    messageWindowContext->textAdvanceInputSuppressed = (command[4] >> 7) & 1;
    messageWindowContext->titleSelectorCode = 0;
    messageWindowContext->yPlacementOffset = command[6];
    return task;
}
