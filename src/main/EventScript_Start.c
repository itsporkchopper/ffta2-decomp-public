#include "types.h"

typedef struct { u8 pad[0xd]; u8 state; u8 threadId; u8 padf; u32 instructionOffset; u32 codeBase; } T;
typedef struct { u32 f0; u32 f4; T *context; } S;

extern S *EventScript_CreateTask(s32, s32, s32, s32);
extern void EventScript_UpdateTask(void);
extern u32 *EventScript_GetScriptOffsets(void);

S *EventScript_Start(s32 scriptId)
{
    S *task;
    T *context;
    u32 *scriptOffsets;
    u32 codeAddress;
    task = EventScript_CreateTask(0x60, (s32)EventScript_UpdateTask, 0x83, 0);
    context = task->context;
    scriptOffsets = EventScript_GetScriptOffsets();
    codeAddress = (u32)scriptOffsets + scriptOffsets[scriptId];
    context->threadId = 0xff;
    context->state = 1;
    context->instructionOffset = 0;
    context->codeBase = codeAddress;
    return task;
}
