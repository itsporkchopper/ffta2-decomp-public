#include "types.h"

extern s32 EventAudio_GetPlayer(s32);
extern void func_020423a0(void);
extern void EventAudio_SetPlayer(s32, s32);
extern void func_02042630(void);

void EventAudio_UnloadPlayer(s32 a)
{
    if (EventAudio_GetPlayer(a) != 0) {
        func_020423a0();
        EventAudio_SetPlayer(a, 0);
    }
    if (a == 1) {
        if (EventAudio_GetPlayer(2) != 0) {
            func_02042630();
            EventAudio_SetPlayer(2, 0);
        }
    }
}
