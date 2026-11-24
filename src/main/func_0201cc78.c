#include "types.h"

extern void func_0201cc20(u32 a, u32 b, u32 c);
extern void SND_InvalidateSeqData(u32 a, u32 b);

void func_0201cc78(u32 a, u32 b, u32 c, u32 d)
{
    func_0201cc20(a, c, d);
    SND_InvalidateSeqData(a, a + b);
}
