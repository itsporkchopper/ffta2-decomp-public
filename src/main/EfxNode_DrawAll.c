#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern L *gEfxCurrentNode;
extern void EfxNode_DrawElements(L *l);

void EfxNode_DrawAll(void)
{
    L *node = gEfxCurrentNodeContext->head;
    L *nextNode;
    goto c;
b:
    nextNode = node->next;
    gEfxCurrentNode = node;
    EfxNode_DrawElements(node);
    node = nextNode;
c:
    if (node != 0) goto b;
}
