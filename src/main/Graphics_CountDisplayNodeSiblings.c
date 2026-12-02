#include "types.h"
typedef struct DisplayInstanceNode { u8 pad[0x2c]; struct DisplayInstanceNode *next; } DisplayInstanceNode;
s32 Graphics_CountDisplayNodeSiblings(DisplayInstanceNode *node)
{
    s32 siblingCount = 0;
    goto cond;
body:
    node = node->next;
    siblingCount++;
cond:
    if (node != 0) goto body;
    return siblingCount;
}
