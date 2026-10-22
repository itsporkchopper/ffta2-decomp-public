#include "types.h"

typedef struct L {
    struct L *prev; struct L *next; u8 pad[8]; s32 id; u8 pad2[0xf4 - 0x14]; void *f4;
    u8 pad3[0x10b - 0xf8]; s8 b;
} L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern void func_0202fa38(L *l);
extern void func_02030454(void *p);
extern u32 func_0202f728(s32 id, s32 b);
extern void func_020290fc(s32 id, s32 b);

void func_0202f9ac(L *l)
{
    G *g = data_02128b80;
    L *p = l->prev;
    L *n;
    if (p != 0) p->next = l->next;
    else g->head = l->next;
    n = l->next;
    if (n != 0) n->prev = l->prev;
    else g->tail = l->prev;
    if (l->f4 != 0) {
        func_0202fa38(l);
        func_02030454(l->f4);
    }
    if (func_0202f728(l->id, l->b) == 0) func_020290fc(l->id, l->b);
    func_02030454(l);
}
