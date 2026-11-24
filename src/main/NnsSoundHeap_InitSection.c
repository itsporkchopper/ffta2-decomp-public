#include "types.h"
extern void NNS_FndInitList(void *l, u32 n);
void NnsSoundHeap_InitSection(void *l)
{
    NNS_FndInitList(l, 0);
}
