#include "types.h"
typedef struct N { u32 p0; u32 id; u8 pad[0x24]; struct N *next; u32 pad2; struct N *child; } N;
N *Graphics_FindDisplayTreeNode(N *n, u32 id)
{
    goto cond;
body:
    if (n->id == id) return n;
    if (n->child != 0) {
        N *r = Graphics_FindDisplayTreeNode(n->child, id);
        if (r != 0) return r;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
