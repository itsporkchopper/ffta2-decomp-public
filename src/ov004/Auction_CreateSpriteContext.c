#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
typedef struct { u8 pad0[8]; u32 used; void *self; u8 pad1[0x38 - 0x10]; u16 f38; u16 f3a; u8 key[0xc]; u32 f48; u32 f4c; u8 pad2[0x6c - 0x50]; u32 f6c; u32 f70; u8 pad3[0x7a - 0x74]; u8 f7a; u8 pad4; u16 f7c; u16 f7e; u16 f80; } Elem;
extern u8 *data_ov004_0213e0c0;
extern Elem *Auction_FindFreeSpriteContext(u8 *a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern Node *List_Prepend(Node *l, void *k);
Elem *Auction_CreateSpriteContext(u32 a, u32 b) {
    Elem *e = Auction_FindFreeSpriteContext(data_ov004_0213e0c0);
    if (e != 0) {
        MI_CpuFill8(e, 0, 0x9c);
        e->used = e->used + 1;
        e->self = e;
        e->f4c = 1;
        e->f7a = 0x1f;
        e->f6c = 0x1000;
        e->f70 = 0x1000;
        e->f80 = 0x8000 - 1;
        e->f3a = b;
        e->f38 = a;
        e->f48 = (u32)e->key;
        *(Node **)(data_ov004_0213e0c0 + 0xa000 + 0x4d8) = List_Prepend(*(Node **)(data_ov004_0213e0c0 + 0xa000 + 0x4d8), e);
    }
    return e;
}
