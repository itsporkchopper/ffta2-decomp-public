#include "event_script_opcode.h"
extern s32 EventAudio_StopPlayer(s32 a);
s32 EventScript_OpStopSoundEffects(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    if (EventAudio_StopPlayer(1) != 0) {
        *(volatile s32 *)(self + 8) = 1;
        return 0x12;
    }
    return 0x10;
}
