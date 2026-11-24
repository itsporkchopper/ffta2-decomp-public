#include "types.h"

extern s32 EventAudio_GetPlayer(s32);
extern void func_02042588(void);

s32 EventAudio_StopPlayer(s32 a)
{
    if (EventAudio_GetPlayer(a) == 0) return 0;
    func_02042588();
    return 1;
}
