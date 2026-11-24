#include "types.h"

typedef struct { u8 pad[0xd]; u8 state; u8 threadId; u8 padf; u32 instructionOffset; u32 codeBase; } T;
typedef struct { u32 f0; u32 f4; T *context; } S;

extern S *EventScript_CreateTask(s32, s32, s16, s32);
extern void EventScript_UpdateTask(void);
extern s32 EventScript_FindThreadSlot(s32);
extern void EventScript_AttachThread(s32, S *);

S *EventScript_Fork(T *parentContext, s32 relativeOffset, u8 threadId)
{
    s32 slotIndex;
    S *task;
    u16 taskId;
    T *context;
    slotIndex = EventScript_FindThreadSlot(threadId);
    if (slotIndex < 0) return 0;
    taskId = slotIndex + 0x84;
    task = EventScript_CreateTask(0x60, (s32)EventScript_UpdateTask, taskId, 0);
    context = task->context;
    EventScript_AttachThread(slotIndex, task);
    context->threadId = threadId;
    context->state = 1;
    context->codeBase = parentContext->codeBase;
    context->instructionOffset = parentContext->instructionOffset + relativeOffset;
    return task;
}
