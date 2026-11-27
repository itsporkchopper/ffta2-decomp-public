#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern L *gEfxCurrentNode;
extern s32 EfxNode_Update(L *l, s32 t);
extern void EfxNode_Release(L *l);

void EfxNode_UpdateAll(s32 delta)
{
    L *node;
    L *nextNode;
    gEfxCurrentNodeContext->f0 += delta >> 12;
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
