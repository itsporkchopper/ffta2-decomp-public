#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[8]; s32 compoundKey; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern void EfxNode_Release(L *l);

void EfxNode_ReleaseExceptSerial(s32 serial)
{
    L *node = gEfxCurrentNodeContext->head;
    L *nextNode;
    goto c;
b:
    nextNode = node->next;
    if ((u8)node->compoundKey != serial) EfxNode_Release(node);
    node = nextNode;
c:
    if (node != 0) goto b;
}
