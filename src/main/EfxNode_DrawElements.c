#include "types.h"

typedef struct N { u8 pad[0x14]; struct N *prev; struct N *next; } N;
typedef struct F { u8 pad[0x264]; u8 f : 2; } F;
extern void EfxElement_DrawByKind(N *n, u8 *o);

void EfxNode_DrawElements(u8 *node)
{
    N *element = *(N **)(node + 0xf8);
    N *nextInTraversal;
    if (element == 0) return;
    if ((*(F **)(node + 0xec))->f == 0) {
        goto c1;
    b1:
        nextInTraversal = element->next;
        EfxElement_DrawByKind(element, node);
        element = nextInTraversal;
    c1:
        if (element != 0) goto b1;
        return;
    }
    element = *(N **)(node + 0x100);
    goto c2;
b2:
    nextInTraversal = element->prev;
    EfxElement_DrawByKind(element, node);
    element = nextInTraversal;
c2:
    if (element != 0) goto b2;
}
