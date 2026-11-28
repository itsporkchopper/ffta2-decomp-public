#include "event_script_opcode.h"
extern void EventScript_DetachThread(u32 p);
s32 EventScript_OpEndThread(EventScriptContext *opcodeContext, u8 *command) {
    u32 *scriptView = (u32 *)opcodeContext;
    EventScript_DetachThread(scriptView[1]); return 0x2d; }
