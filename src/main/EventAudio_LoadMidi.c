#include "types.h"
#include "snd_player.h"

extern const char gEventMidiPakPath[];
extern s32 EventAudio_GetMidiArchiveIndex(void);
extern SndPlayer *SndPlayer_LoadPackedArchive(s32, const char *, s32, s32);

SndPlayer *EventAudio_LoadMidi(s32 midiEntryId)
{
    s32 b = 6;
    if (midiEntryId == 1) b = 8;
    if (midiEntryId == 0x11) b = 9;
    return SndPlayer_LoadPackedArchive(EventAudio_GetMidiArchiveIndex(), gEventMidiPakPath, midiEntryId, b);
}
