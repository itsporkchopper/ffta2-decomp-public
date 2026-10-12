#include "types.h"
typedef struct Node Node;
typedef struct { u8 pad0[8]; u32 used; u32 f0c; u32 flags; u16 id; u16 b; } Elem;
extern u8 *data_ov004_0213e0c0;
extern Elem *func_ov004_021338a4(u8 *a);
extern void func_02009594(void *p, u32 v, u32 n);
extern Node *func_020415a0(Node *l, void *k);
void func_ov004_021338ec(u8 *a, u32 id, u32 b, u32 flagA, u32 flagB) {
    Elem *e = func_ov004_021338a4(data_ov004_0213e0c0);
    if (e == 0) return;
    func_02009594(e, 0, 0x18);
    e->used = e->used + 1;
    e->f0c = 0;
    e->id = id;
    e->b = b;
    if (flagA != 0) e->flags |= 1;
    if (flagB != 0) e->flags |= 2;
    *(Node **)(a + 0x90) = func_020415a0(*(Node **)(a + 0x90), e);
}
