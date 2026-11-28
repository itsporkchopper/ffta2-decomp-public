#include "event_script_opcode.h"
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_RequestDrain(void);
s32 EventScript_OpDrainStream(EventScriptContext *scriptContext, u8 *command)
{
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    AudioStream_RequestDrain();
    return 0x26;
}
