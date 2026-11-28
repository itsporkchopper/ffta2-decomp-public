#include "event_script_opcode.h"
s32 EventScript_OpWaitFramesU32(EventScriptContext *opcodeContext, u8 *command) {
    u32 *scriptView = (u32 *)opcodeContext;
    scriptView[2] = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24); return 0x12; }
