#include "event_script_opcode.h"
extern void EventAudio_UnloadPlayer(u32);
s32 EventScript_OpUnloadSoundEffects(EventScriptContext *o, u8 *p)
{
    EventAudio_UnloadPlayer(1);
    return 0x10;
}
