#include "types.h"

#include "efx_node.h"

EfxNode *EfxNode_Find(s32 compoundKey, s32 commandEntryId, s32 resourceId)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    EfxNode *nextNode;
    goto cc;
bb:
    nextNode = node->next;
    if (node->compoundKey == compoundKey && node->commandEntryId == commandEntryId && node->resourceId == resourceId) return node;
    node = nextNode;
cc:
    if (node != 0) goto bb;
    return 0;
}
