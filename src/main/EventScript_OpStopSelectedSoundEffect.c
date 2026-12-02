#include "event_script_context.h"
extern s32 EventAudio_StopPlayer(u8 playerIndex);

s32 EventScript_OpStopSelectedSoundEffect(EventScriptContext *opcodeContext, u8 *cmd) {
    if (EventAudio_StopPlayer(cmd[2] != 0 ? 2 : 1) != 0) { opcodeContext->waitValue = 1; return 0x12; }
    return 0x10;
}
