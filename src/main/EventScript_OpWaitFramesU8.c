#include "event_script_opcode.h"
s32 EventScript_OpWaitFramesU8(EventScriptContext *opcodeContext, u8 *command) {
    u32 *scriptView = (u32 *)opcodeContext;
    scriptView[2] = command[2]; return 0x12; }
