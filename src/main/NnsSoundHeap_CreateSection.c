#include "types.h"
typedef struct S { u32 f0; u8 f4[1]; } S;
extern u32 NNS_FndAllocFromFrmHeapEx(u32 a, u32 b, u32 c);
extern void NnsSoundHeap_InitSection(void);
extern void NNS_FndAppendListObject(void *l, u32 n);
u32 NnsSoundHeap_CreateSection(S *s)
{
    u32 n = NNS_FndAllocFromFrmHeapEx(s->f0, 0x14, 4);
    if (n == 0) return 0;
    NnsSoundHeap_InitSection();
    NNS_FndAppendListObject(s->f4, n);
    return 1;
}
