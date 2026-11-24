#include "types.h"

typedef struct N { u8 pad[0x18]; struct N *next; } N;
extern void EfxElement_UpdateByKind(N *, void *, u32);

void EfxNode_UpdateElementsFixedStep(u8 *node)
{
    N *element;
    N *nextElement;
    if (*(u32 *)(node + 0xec) == 0 || (element = *(N **)(node + 0xf8)) == 0) return;
    goto cond;
body:
    nextElement = element->next;
    EfxElement_UpdateByKind(element, node, 0x2000);
    element = nextElement;
cond:
    if (element != 0) goto body;
}
