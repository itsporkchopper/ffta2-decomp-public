#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[0xf4 - 8]; void *f4; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern L *func_02030338(s32 n, s32 z);
extern void func_02009594(void *p, s32 v, s32 n);

L *func_0202f93c(void)
{
    G *g = data_02128b80;
    L *l = func_02030338(0x13c, 0);
    if (l == 0) return 0;
    func_02009594(l, 0, 0x13c);
    l->f4 = 0;
    if (g->tail != 0) g->tail->next = l;
    l->prev = g->tail;
    l->next = 0;
    g->tail = l;
    if (g->head == 0) g->head = l;
    return l;
}
