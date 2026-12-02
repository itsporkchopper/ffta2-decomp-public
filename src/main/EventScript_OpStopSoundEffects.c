#include "event_script_context.h"
extern s32 EventAudio_StopPlayer(s32 playerIndex);
s32 EventScript_OpStopSoundEffects(EventScriptContext *opcodeContext, u8 *command) {
    if (EventAudio_StopPlayer(1) != 0) {
        ((volatile EventScriptContext *)opcodeContext)->waitValue = 1;
        return 0x12;
    }
    return 0x10;
}
