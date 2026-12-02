#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"

extern void Mem_Free(EventScriptTaskContext *);

void EventScript_FinalizeTaskContext(TaskRecord *task)
{
    EventScriptTaskContext *context = task->context;
    EventScriptContext *parentContext = context->parentContext;
    if (parentContext != 0) parentContext->childFinished = 1;
    Mem_Free(context);
    task->context = 0;
}
