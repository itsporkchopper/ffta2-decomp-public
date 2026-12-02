#include "types.h"

#include "efx_node.h"
extern s32 EfxNode_Update(EfxNode *node, s32 increment);
extern void EfxNode_Release(EfxNode *node);

void EfxNode_UpdateAll(s32 delta)
{
    EfxNode *node;
    EfxNode *nextNode;
    gEfxCurrentNodeContext->elapsedTicks += delta >> 12;
    node = gEfxCurrentNodeContext->head;
    goto c;
b:
    nextNode = node->next;
    gEfxCurrentNode = node;
    if (EfxNode_Update(node, delta) == 0) EfxNode_Release(node);
    node = nextNode;
c:
    if (node != 0) goto b;
}
