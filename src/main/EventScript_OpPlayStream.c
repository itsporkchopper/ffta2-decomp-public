#include "types.h"
extern u8 *func_020bcb88(void);
extern void EventAudio_PlayStream(u32, u32);
s32 EventScript_OpPlayStream(void *o, u8 *p)
{
    u8 *g = func_020bcb88();
    u32 a = p[2];
    u32 b = p[3];
    if (a == 0xff) a = g[0xf];
    EventAudio_PlayStream(a, b);
    return 0x10;
}
