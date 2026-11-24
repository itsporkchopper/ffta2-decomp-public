#include "types.h"
extern s32 EventAudio_GetPlayer(u32);
extern void func_020a2a64(u32);
extern u32 EventAudio_GetSoundEffectArchiveIndex(void);
extern s32 func_0204222c(u32, const char *, u32, u32);
extern const char gEventSePakPath[];
extern void EventAudio_SetPlayer(u32, s32);
s32 EventScript_OpLoadSoundEffects(u32 *o, u32 p)
{
    s32 r;
    r = EventAudio_GetPlayer(1);
    p = ((u8 *)p)[2];
    if (r != 0) return 0x10;
    func_020a2a64(0xe);
    r = func_0204222c(EventAudio_GetSoundEffectArchiveIndex(), gEventSePakPath, p, 1);
    o[2] = 1;
    EventAudio_SetPlayer(1, r);
    return 0x25;
}
