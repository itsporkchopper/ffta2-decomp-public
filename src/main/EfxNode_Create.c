#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[0xf4 - 8]; void *payload; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern L *Mem_AllocTailByCategory(s32 n, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

L *EfxNode_Create(void)
{
    G *context = gEfxCurrentNodeContext;
    L *node = Mem_AllocTailByCategory(0x13c, 0);
    if (node == 0) return 0;
    MI_CpuFill8(node, 0, 0x13c);
    node->payload = 0;
    if (context->tail != 0) context->tail->next = node;
    node->prev = context->tail;
    node->next = 0;
    context->tail = node;
    if (context->head == 0) context->head = node;
    return node;
}
