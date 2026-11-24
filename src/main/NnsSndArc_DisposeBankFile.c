#include "types.h"

extern void NnsSndArc_ClearDisposedFileAddress(u32 a, u32 b, u32 c);
extern void SND_InvalidateBankData(u32 a, u32 b);
extern void SND_DestroyBank(u32 a);

void NnsSndArc_DisposeBankFile(u32 a, u32 b, u32 c, u32 d)
{
    NnsSndArc_ClearDisposedFileAddress(a, c, d);
    SND_InvalidateBankData(a, a + b);
    SND_DestroyBank(a);
}
