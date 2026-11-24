#include "types.h"

extern const char gEventMidiPakPath[];
extern s32 EventAudio_GetMidiArchiveIndex(void);
extern void SndPlayer_LoadPackedArchive(s32, const char *, s32, s32);

void EventAudio_LoadMidi(s32 a)
{
    s32 b = 6;
    if (a == 1) b = 8;
    if (a == 0x11) b = 9;
    SndPlayer_LoadPackedArchive(EventAudio_GetMidiArchiveIndex(), gEventMidiPakPath, a, b);
}
