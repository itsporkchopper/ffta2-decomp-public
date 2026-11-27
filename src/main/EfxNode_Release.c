#include "types.h"

typedef struct L {
    struct L *prev; struct L *next; u8 pad[8]; s32 compoundKey; u8 pad2[0xf4 - 0x14]; void *payload;
    u8 pad3[0x10b - 0xf8]; s8 contextIndex;
} L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;
extern void EfxNode_ReleaseElements(L *l);
extern void Mem_FreeAny(void *p);
extern u32 EfxNode_RemoveTransformKeyReference(s32 id, s32 b);
extern void EfxTransform_ReleaseByKeyAndContext(s32 id, s32 b);

void EfxNode_Release(L *node)
{
    G *context = gEfxCurrentNodeContext;
    L *previousNode = node->prev;
    L *nextNode;
    if (previousNode != 0) previousNode->next = node->next;
    else context->head = node->next;
    nextNode = node->next;
    if (nextNode != 0) nextNode->prev = node->prev;
    else context->tail = node->prev;
    if (node->payload != 0) {
        EfxNode_ReleaseElements(node);
        Mem_FreeAny(node->payload);
    }
    if (EfxNode_RemoveTransformKeyReference(node->compoundKey, node->contextIndex) == 0) EfxTransform_ReleaseByKeyAndContext(node->compoundKey, node->contextIndex);
    Mem_FreeAny(node);
}
