#include "types.h"
typedef struct E { u32 a; u32 b; } E;
typedef struct S { u8 pad[0x3c]; s32 f3c; s32 f40; s32 f44; s32 f48; u8 f4c[1]; } S;
extern E gNnsStreamChannels[];
extern u32 SND_CalcChannelVolume(s32 a);
extern void SND_SetChannelVolume(u32 a, u32 b, u32 c);
void NNS_SndStrmSetVolume(S *s, s32 v)
{
    u32 ch;
    s32 i;
    s->f3c = v;
    for (i = 0; i < s->f48; i++) {
        s32 r;
        ch = s->f4c[i];
        r = SND_CalcChannelVolume(s->f3c + gNnsStreamChannels[ch].b);
        SND_SetChannelVolume(1 << ch, r & 0xff, r >> 8);
    }
}
