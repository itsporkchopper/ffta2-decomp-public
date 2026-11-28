#include "event_script_opcode.h"
extern void EventScript_CreateChoiceWindowTask(u32 a, u32 b, u32 c);
s32 EventScript_OpCreateTemplateChoiceWindow(EventScriptContext *opcodeContext, u8 *opcodeCommand) {
    u32 scriptView = (u32)opcodeContext;
    u32 commandView = (u32)opcodeCommand;
    EventScript_CreateChoiceWindowTask(scriptView, commandView, 1);
    return 0x13;
}
