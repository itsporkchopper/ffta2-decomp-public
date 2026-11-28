#include "event_script_opcode.h"
extern s32 EventAudio_GetPlayer(u8 a);
extern void SndPlayer_Start(s32 a, s32 b);
s32 EventScript_OpPlaySelectedSoundEffect(EventScriptContext *self, u8 *cmd) {
    s32 r = EventAudio_GetPlayer(cmd[2] != 0 ? 2 : 1);
    if (r != 0) {
        SndPlayer_Start(r, cmd[2]);
    }
    return 0x10;
}
