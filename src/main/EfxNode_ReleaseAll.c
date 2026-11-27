#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern void EfxNode_Release(L *l);

void EfxNode_ReleaseAll(void)
{
    L *node = gEfxCurrentNodeContext->head;
    L *nextNode;
    goto c;
b:
    nextNode = node->next;
    EfxNode_Release(node);
    node = nextNode;
c:
    if (node != 0) goto b;
    gEfxCurrentNodeContext->head = 0;
    gEfxCurrentNodeContext->tail = 0;
    gEfxCurrentNodeContext->f0 = 0;
}
