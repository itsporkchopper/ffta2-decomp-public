#include "event_script_context.h"
extern s32 EventAudio_GetCurrentMidiId(void);
extern void EventAudio_UnloadPlayer(u32);
extern void EventAudio_SetCurrentMidiId(u32);
extern void Sound_RequestCommonBanks(u32);
s32 EventScript_OpUnloadMidi(EventScriptContext *opcodeContext, u8 *command)
{
    s32 currentMidiId = EventAudio_GetCurrentMidiId();
    EventAudio_UnloadPlayer(0);
    EventAudio_SetCurrentMidiId(0xff);
    if (currentMidiId != 0x11) return 0x10;
    Sound_RequestCommonBanks(3);
    opcodeContext->waitValue = 3;
    return 0x28;
}
