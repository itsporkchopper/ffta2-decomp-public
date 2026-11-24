#include "types.h"

extern s32 EventAudio_GetPlayer(s32);
extern void SndPlayer_UnloadArchive(void);
extern void EventAudio_SetPlayer(s32, s32);
extern void SndPlayer_ReleaseArchiveView(void);

void EventAudio_UnloadPlayer(s32 a)
{
    if (EventAudio_GetPlayer(a) != 0) {
        SndPlayer_UnloadArchive();
        EventAudio_SetPlayer(a, 0);
    }
    if (a == 1) {
        if (EventAudio_GetPlayer(2) != 0) {
            SndPlayer_ReleaseArchiveView();
            EventAudio_SetPlayer(2, 0);
        }
    }
}
