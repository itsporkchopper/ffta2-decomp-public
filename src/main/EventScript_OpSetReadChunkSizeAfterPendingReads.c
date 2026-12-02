#include "event_script_context.h"
extern s32 EventAudio_IsStreamActive(void);
s32 EventScript_OpSetReadChunkSizeAfterPendingReads(EventScriptContext *opcodeContext, u8 *cmd) {
    if (cmd[2] != 0) {
        if (EventAudio_IsStreamActive() != 0) {
            opcodeContext->waitValue = 0x800;
        } else {
            opcodeContext->waitValue = 0x40000;
        }
    } else {
        opcodeContext->waitValue = 0x800;
    }
    return 0x2c;
}
