#include "event_script_context.h"
s32 EventScript_OpWaitFramesU8(EventScriptContext *opcodeContext, u8 *command) {
    opcodeContext->waitValue = command[2]; return 0x12; }
