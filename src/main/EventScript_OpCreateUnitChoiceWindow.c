#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpCreateUnitChoiceWindow(EventScriptContext *opcodeContext, u8 *opcodeCommand) {
    EventScript_CreateChoiceWindowTask(opcodeContext, opcodeCommand, 0); return 0x13; }
