#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 used; u32 pad; u8 *obj; };
typedef struct { u8 pad0[8]; s32 used; u8 pad1[0x90 - 12]; Node *l90; Node *l94; } Elem;
extern u8 *data_ov004_0213e0c0;
extern Node *List_Remove(Node *l, void *k);
extern void SpriteAnim_Release(u8 *a, u8 *o);
void Auction_ReleaseSpriteContext(Elem *e) {
    Node *n;
    Node *next;
    e->used = e->used - 1;
    if (e->used > 0) return;
    *(Node **)(data_ov004_0213e0c0 + 0xa000 + 0x4d8) = List_Remove(*(Node **)(data_ov004_0213e0c0 + 0xa000 + 0x4d8), e);
    n = e->l90;
    goto c1;
b1:
    next = n->next;
    n->used = 0;
    e->l90 = List_Remove(e->l90, n);
    n = next;
c1:
    if (n != 0) goto b1;
    n = e->l94;
    goto c2;
b2:
    SpriteAnim_Release(data_ov004_0213e0c0 + 0x1ec + 0x3c00, n->obj);
    n = e->l94 = List_Remove(e->l94, n);
c2:
    if (n != 0) goto b2;
}
