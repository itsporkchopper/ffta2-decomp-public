#include "types.h"

extern void func_0201cc20(u32 a, u32 b, u32 c);
extern void SND_InvalidateWaveData(u32 a, u32 b);
extern void SND_DestroyWaveArc(u32 a);

void func_0201ccd0(u32 a, u32 b, u32 c, u32 d)
{
    func_0201cc20(a, c, d);
    SND_InvalidateWaveData(a, a + b);
    SND_DestroyWaveArc(a);
}
