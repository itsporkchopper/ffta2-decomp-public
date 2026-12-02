#include "efx_transform_attachment.h"

#include "efx_node.h"
extern void EfxNode_UpdateElementsFixedStep(EfxNode *node);

void EfxNode_UpdateFilteredTransformElementsFixedStep(void)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    EfxNode *nextNode;
    EfxTransformAttachmentState *transform;
    EfxTransformResourcePrefix *transformResource;
    goto c;
b:
    nextNode = node->next;
    if (node->nodeResource->transformBindingMode == 2) {
        transform = EfxTransform_Find(node->compoundKey, node->nodeResource->transformResourceId);
        if (transform != 0) {
            EfxAttachedPathResource *attachedResource;
            transformResource = transform->resource;
            attachedResource = (EfxAttachedPathResource *)transformResource;
            if (transformResource->pathKind == 0
                    && (attachedResource->attachment.attachmentKind == 0xb || attachedResource->attachment.attachmentKind == 0x12)
                    && node->elementResource->kind == 0x40) {
                gEfxCurrentNode = node;
                EfxNode_UpdateElementsFixedStep(node);
            }
        }
    }
    node = nextNode;
c:
    if (node != 0) goto b;
}
