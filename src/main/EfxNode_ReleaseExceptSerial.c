#include "types.h"

#include "efx_node.h"
extern void EfxNode_Release(EfxNode *node);

void EfxNode_ReleaseExceptSerial(s32 serial)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    EfxNode *nextNode;
    goto c;
b:
    nextNode = node->next;
    if ((u8)node->compoundKey != serial) EfxNode_Release(node);
    node = nextNode;
c:
    if (node != 0) goto b;
}
