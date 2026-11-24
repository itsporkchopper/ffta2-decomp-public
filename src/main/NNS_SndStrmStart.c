#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; s32 f24_1 : 1; u8 pad2[0x18]; s32 f40; u32 f44; } S;
extern void SND_StartTimer(u32 a, u32 b, u32 c, u32 d);
extern void PM_PrependPreSleepCallback(void *p);
extern void PM_AppendPostSleepCallback(void *p);
void NNS_SndStrmStart(S *s)
{
    SND_StartTimer(s->f44, 0, 1 << s->f40, 0);
    if (s->f24_1) return;
    PM_PrependPreSleepCallback((u8 *)s + 8);
    PM_AppendPostSleepCallback((u8 *)s + 0x14);
    s->f24_1 = 1;
}
