#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpCreateUnitRemovalTask(EventScriptContext *context, u8 *command) { EventScript_CreateUnitRemovalTask(context, command); return 0x13; }
