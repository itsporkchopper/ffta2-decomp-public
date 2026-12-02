#include "types.h"

#include "efx_node.h"
extern void *Mem_AllocTailByCategory(s32 n, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

EfxNode *EfxNode_Create(void)
{
    EfxNodeContext *context = gEfxCurrentNodeContext;
    EfxNode *node = Mem_AllocTailByCategory(0x13c, 0);
    if (node == 0) return 0;
    MI_CpuFill8(node, 0, 0x13c);
    node->elementPool = 0;
    if (context->tail != 0) context->tail->next = node;
    node->prev = context->tail;
    node->next = 0;
    context->tail = node;
    if (context->head == 0) context->head = node;
    return node;
}
