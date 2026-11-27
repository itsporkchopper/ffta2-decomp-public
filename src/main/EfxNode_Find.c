#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[6]; u8 b0e; u8 b0f; s32 compoundKey; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;

L *EfxNode_Find(s32 compoundKey, s32 b, s32 c)
{
    L *node = gEfxCurrentNodeContext->head;
    L *nextNode;
    goto cc;
bb:
    nextNode = node->next;
    if (node->compoundKey == compoundKey && node->b0e == b && node->b0f == c) return node;
    node = nextNode;
cc:
    if (node != 0) goto bb;
    return 0;
}
