#include "types.h"

typedef struct N { struct N *next; struct N *prev; u8 pad[4]; s16 id; s8 a; s8 b; } N;
typedef struct { N *head; N *tail; } G;
extern G *gEfxCurrentResourceNodeListPointerStorage;

N *Efx_FindResourceNodeByKeyParts(s16 id, s8 a, s8 b) {
    N *n = gEfxCurrentResourceNodeListPointerStorage->head;
    goto cond;
body:
    if (n->id == id && n->a == a && n->b == b) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
