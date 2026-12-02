#include "event_script_opcode.h"
extern u32 EventAudio_GetPlayer(u32);
extern void SndPlayer_Start(u32, u32);
s32 EventScript_OpPlaySoundEffect(EventScriptContext *scriptContext, u8 *command)
{
    u32 player = EventAudio_GetPlayer(1);
    if (player != 0) SndPlayer_Start(player, command[2]);
    return 0x10;
}
