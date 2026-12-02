#include "event_script_context.h"
#include "event_script_task.h"
#include "types.h"

extern u32 *EventScript_GetScriptOffsets(void);

TaskRecord *EventScript_Start(s32 scriptId)
{
    TaskRecord *task;
    EventScriptContext *context;
    u32 *scriptOffsets;
    u8 *programBase;
    task = EventScript_CreateTask(sizeof(EventScriptContext), EventScript_UpdateTask, 0x83, 0);
    context = task->context;
    scriptOffsets = EventScript_GetScriptOffsets();
    programBase = (u8 *)scriptOffsets + scriptOffsets[scriptId];
    context->threadId = 0xff;
    context->state = 1;
    context->commandOffset = 0;
    context->programBase = programBase;
    return task;
}
