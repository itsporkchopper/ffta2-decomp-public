#include "types.h"

#include "efx_node.h"
extern void EfxNode_Release(EfxNode *node);

void EfxNode_ReleaseAll(void)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    EfxNode *nextNode;
    goto c;
b:
    nextNode = node->next;
    EfxNode_Release(node);
    node = nextNode;
c:
    if (node != 0) goto b;
    gEfxCurrentNodeContext->head = 0;
    gEfxCurrentNodeContext->tail = 0;
    gEfxCurrentNodeContext->elapsedTicks = 0;
}
