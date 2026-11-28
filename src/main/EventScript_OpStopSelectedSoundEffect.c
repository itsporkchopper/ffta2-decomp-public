#include "event_script_opcode.h"
extern s32 EventAudio_StopPlayer(u8 a);

s32 EventScript_OpStopSelectedSoundEffect(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    if (EventAudio_StopPlayer(cmd[2] != 0 ? 2 : 1) != 0) { *(s32 *)(self + 8) = 1; return 0x12; }
    return 0x10;
}
