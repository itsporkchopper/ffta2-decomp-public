#include "types.h"

#include "efx_node.h"
extern void EfxNode_DrawElements(EfxNode *node);

void EfxNode_DrawAll(void)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    EfxNode *nextNode;
    goto c;
b:
    nextNode = node->next;
    gEfxCurrentNode = node;
    EfxNode_DrawElements(node);
    node = nextNode;
c:
    if (node != 0) goto b;
}
