#include "event_script_opcode.h"
extern u32 EventAudio_GetPlayer(u32);
extern void SndPlayer_FadeVolume(u32, u32, u32);
extern void SndPlayer_Start(u32, u32);
s32 EventScript_OpStartMidi(EventScriptContext *scriptContext, u8 *command)
{
    u32 player = EventAudio_GetPlayer(0);
    if (player != 0) {
        SndPlayer_FadeVolume(player, 0, 0x64);
        SndPlayer_Start(player, 0);
    }
    return 0x10;
}
