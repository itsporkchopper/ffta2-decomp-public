#include "event_script_opcode.h"
extern s32 EventAudio_GetPlayer(u8 i);
extern void SndPlayer_Start(s32 player, s32 sequenceId);
s32 EventScript_OpPlaySelectedSoundEffect(EventScriptContext *self, u8 *cmd) {
    s32 player = EventAudio_GetPlayer(cmd[2] != 0 ? 2 : 1);
    if (player != 0) {
        SndPlayer_Start(player, cmd[2]);
    }
    return 0x10;
}
