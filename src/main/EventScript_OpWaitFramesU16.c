#include "event_script_context.h"
s32 EventScript_OpWaitFramesU16(EventScriptContext *opcodeContext, u8 *command) {
    opcodeContext->waitValue = command[2] | (command[3] << 8); return 0x12; }
