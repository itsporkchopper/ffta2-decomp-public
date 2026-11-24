#include "types.h"
typedef struct Node Node;
typedef struct { u8 pad0[8]; u32 used; u32 f0c; u32 flags; u16 id; u16 b; } Elem;
extern u8 *data_ov004_0213e0c0;
extern Elem *Auction_FindFreeSpriteCommand(u8 *a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern Node *List_Append(Node *l, void *k);
void Auction_QueueSpriteAnimationCommand(u8 *a, u32 id, u32 b, u32 flagA, u32 flagB) {
    Elem *e = Auction_FindFreeSpriteCommand(data_ov004_0213e0c0);
    if (e == 0) return;
    MI_CpuFill8(e, 0, 0x18);
    e->used = e->used + 1;
    e->f0c = 0;
    e->id = id;
    e->b = b;
    if (flagA != 0) e->flags |= 1;
    if (flagB != 0) e->flags |= 2;
    *(Node **)(a + 0x90) = List_Append(*(Node **)(a + 0x90), e);
}
