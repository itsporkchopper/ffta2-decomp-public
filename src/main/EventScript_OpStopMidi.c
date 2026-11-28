#include "event_script_opcode.h"
extern s32 EventAudio_StopPlayer(u32);
s32 EventScript_OpStopMidi(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    if (EventAudio_StopPlayer(0) != 0) {
        scriptView[2] = 1;
        return 0x12;
    }
    return 0x10;
}
