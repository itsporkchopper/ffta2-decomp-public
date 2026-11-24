#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 used; u32 id; u8 *obj; };
typedef struct { u8 pad[0x10]; Node pool[2]; u8 pad2[0x94 - 0x38]; Node *head; } Ctx;
extern Node *List_FindByKey(Node *l, void *k);
extern Node *List_Remove(Node *l, void *k);
extern void SpriteAnim_Release(void *a, void *b);
#pragma opt_strength_reduction off
Node *Auction_FindOrRecycleSpriteCacheEntry(u8 *base, Ctx *c) {
    u32 i;
    Node *n;
    i = 0;
    goto cond;
body:
    if (c->pool[i].used == 0) return &c->pool[i];
    i++;
cond:
    if (i < 2) goto body;
    n = c->head;
    goto c2;
b2:
    n = n->next;
c2:
    if (n->next != 0) goto b2;
    if (List_FindByKey(*(Node **)(n->obj + 0x150), (u8 *)c + 0x3c) != 0) {
        *(Node **)(n->obj + 0x150) = List_Remove(*(Node **)(n->obj + 0x150), (u8 *)c + 0x3c);
    }
    n->used = 0;
    c->head = List_Remove(c->head, n);
    SpriteAnim_Release(base + 0x1ec + 0x3c00, n->obj);
    return n;
}
