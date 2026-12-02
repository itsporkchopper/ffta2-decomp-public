#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpCreateUnitPositionTask(EventScriptContext *context, u8 *command) {
    EventScript_CreateUnitPositionTask(context, command);
    return 0x13;
}
