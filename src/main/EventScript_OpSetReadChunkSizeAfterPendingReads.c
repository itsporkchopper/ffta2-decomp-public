#include "event_script_opcode.h"
extern s32 EventAudio_IsStreamActive(void);
s32 EventScript_OpSetReadChunkSizeAfterPendingReads(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    if (cmd[2] != 0) {
        if (EventAudio_IsStreamActive() != 0) {
            *(s32 *)(self + 8) = 0x800;
        } else {
            *(s32 *)(self + 8) = 0x40000;
        }
    } else {
        *(s32 *)(self + 8) = 0x800;
    }
    return 0x2c;
}
