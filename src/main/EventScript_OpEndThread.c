#include "event_script_task.h"
#include "event_script_context.h"
s32 EventScript_OpEndThread(EventScriptContext *opcodeContext, u8 *command) {
    EventScript_DetachThread(opcodeContext->task); return 0x2d; }
