#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpCreateArgumentMessageWindowTask(EventScriptContext *context, u8 *command) { EventScript_CreateArgumentMessageWindowTask(context, command); return 0x13; }
