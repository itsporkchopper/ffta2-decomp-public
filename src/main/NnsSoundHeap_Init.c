#include "types.h"
typedef struct S { u32 f0; u8 f4[1]; } S;
extern void NNS_FndInitList(void *l, u32 n);
extern u32 NnsSoundHeap_CreateSection(S *heap);
BOOL NnsSoundHeap_Init(S *s, u32 v)
{
    NNS_FndInitList(s->f4, 0xc);
    s->f0 = v;
    return NnsSoundHeap_CreateSection(s) != 0;
}
