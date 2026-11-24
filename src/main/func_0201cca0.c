#include "types.h"

extern void func_0201cc20(u32 a, u32 b, u32 c);
extern void SND_InvalidateBankData(u32 a, u32 b);
extern void SND_DestroyBank(u32 a);

void func_0201cca0(u32 a, u32 b, u32 c, u32 d)
{
    func_0201cc20(a, c, d);
    SND_InvalidateBankData(a, a + b);
    SND_DestroyBank(a);
}
