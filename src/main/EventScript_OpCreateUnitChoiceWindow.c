#include "event_script_opcode.h"
extern void EventScript_CreateChoiceWindowTask(void *a, void *b, s32 c);
s32 EventScript_OpCreateUnitChoiceWindow(EventScriptContext *opcodeContext, u8 *opcodeCommand) {
    void *a = (void *)opcodeContext;
    void *b = (void *)opcodeCommand;
    EventScript_CreateChoiceWindowTask(a, b, 0); return 0x13; }
