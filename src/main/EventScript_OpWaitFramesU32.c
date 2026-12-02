#include "event_script_context.h"
s32 EventScript_OpWaitFramesU32(EventScriptContext *opcodeContext, u8 *command) {
    opcodeContext->waitValue = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24); return 0x12; }
