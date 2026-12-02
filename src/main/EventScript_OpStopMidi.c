#include "event_script_context.h"
extern s32 EventAudio_StopPlayer(u32);
s32 EventScript_OpStopMidi(EventScriptContext *opcodeContext, u8 *command)
{
    if (EventAudio_StopPlayer(0) != 0) {
        opcodeContext->waitValue = 1;
        return 0x12;
    }
    return 0x10;
}
