#include "event_script_opcode.h"
extern void EventAudio_UnloadPlayer(u32);
s32 EventScript_OpUnloadSoundEffects(EventScriptContext *scriptContext, u8 *command)
{
    EventAudio_UnloadPlayer(1);
    return 0x10;
}
