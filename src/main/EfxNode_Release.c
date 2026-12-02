#include "efx_transform_attachment.h"

#include "efx_node.h"
extern void EfxNode_ReleaseElements(EfxNode *node);
extern void Mem_FreeAny(void *ptr);
extern u32 EfxNode_RemoveTransformKeyReference(s32 compoundKey, s32 contextIndex);

void EfxNode_Release(EfxNode *node)
{
    EfxNodeContext *context = gEfxCurrentNodeContext;
    EfxNode *previousNode = node->prev;
    EfxNode *nextNode;
    if (previousNode != 0) previousNode->next = node->next;
    else context->head = node->next;
    nextNode = node->next;
    if (nextNode != 0) nextNode->prev = node->prev;
    else context->tail = node->prev;
    if (node->elementPool != 0) {
        EfxNode_ReleaseElements(node);
        Mem_FreeAny(node->elementPool);
    }
    if (EfxNode_RemoveTransformKeyReference(node->compoundKey, node->attachmentIndex) == 0) EfxTransform_ReleaseByKeyAndContext(node->compoundKey, node->attachmentIndex);
    Mem_FreeAny(node);
}
