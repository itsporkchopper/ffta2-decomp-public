#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct Node {
    u8 pad0[0xe4];
    struct Node *prev;
    struct Node *next;
    u8 pad1[8];
    u8 h;
} Node;
typedef struct { Node *first; Node *last; } G;
typedef struct { u8 pad[0x1fc]; u32 v; } H;
extern G *gEfxCurrentTransformList;
extern H *gEfxCurrentInstance;

void EfxTransform_ReleaseExceptCurrentAndKey(u16 a)
{
    u16 t = a;
    u8 b = *(u8 *)&t;
    Node *n = gEfxCurrentTransformList->first;
    Node *next;
    goto cond;
body:
    next = n->next;
    if (n->h != gEfxCurrentInstance->v && n->h != b) {
        if (n->prev != 0) n->prev->next = next;
        else gEfxCurrentTransformList->first = next;
        if (next != 0) next->prev = n->prev;
        else gEfxCurrentTransformList->last = n->prev;
        Mem_FreeAny(n);
    }
    n = next;
cond:
    if (n != 0) goto body;
}
