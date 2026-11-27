#include "types.h"
extern s32 EventAudio_GetCurrentMidiId();
s32 EventScript_QueryCurrentMidiId()
{
    return EventAudio_GetCurrentMidiId();
}
