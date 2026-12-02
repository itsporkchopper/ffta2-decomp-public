#include "types.h"

#include "efx_node.h"

u32 EfxNode_HasSequenceTag(s32 tag)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    goto c;
b:
    {
        u8 nodeTag = node->sequenceTag;
        node = node->next;
        if (nodeTag == tag) return 1;
    }
c:
    if (node != 0) goto b;
    return 0;
}
