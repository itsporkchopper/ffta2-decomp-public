#include "types.h"
typedef struct N { u32 p0; u32 id; u8 pad[0x24]; struct N *next; u32 pad2; struct N *child; } N;
N *Graphics_FindDisplayTreeNode(N *node, u32 id)
{
    goto cond;
body:
    if (node->id == id) return node;
    if (node->child != 0) {
        N *found = Graphics_FindDisplayTreeNode(node->child, id);
        if (found != 0) return found;
    }
    node = node->next;
cond:
    if (node != 0) goto body;
    return 0;
}
