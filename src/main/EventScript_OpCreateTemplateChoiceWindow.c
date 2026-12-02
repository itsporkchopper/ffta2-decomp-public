#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpCreateTemplateChoiceWindow(EventScriptContext *opcodeContext, u8 *opcodeCommand) {
    EventScript_CreateChoiceWindowTask(opcodeContext, opcodeCommand, 1);
    return 0x13;
}
