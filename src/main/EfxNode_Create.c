#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[0xf4 - 8]; void *f4; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern L *Mem_AllocTailByCategory(s32 n, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

L *EfxNode_Create(void)
{
    G *g = data_02128b80;
    L *l = Mem_AllocTailByCategory(0x13c, 0);
    if (l == 0) return 0;
    MI_CpuFill8(l, 0, 0x13c);
    l->f4 = 0;
    if (g->tail != 0) g->tail->next = l;
    l->prev = g->tail;
    l->next = 0;
    g->tail = l;
    if (g->head == 0) g->head = l;
    return l;
}
