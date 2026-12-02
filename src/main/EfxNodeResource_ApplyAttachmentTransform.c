#include "efx_transform_attachment.h"

extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_SetCurrent(void *source);
extern void Mtx_TransformPoint(void *src, void *out);

#include "efx_node.h"

void EfxNodeResource_ApplyAttachmentTransform(EfxNode *node)
{
    EfxElementVec4 attachmentPosition[1]; /* Keep the native stack protector for this scratch buffer. */
    EfxNodeResource *nodeResource = node->nodeResource;
    EfxTransformAttachmentState *transform;
    if (nodeResource->transformResourceId == 0) return;
    switch (nodeResource->transformBindingMode) {
    case 3:
        transform = EfxTransform_Find(node->compoundKey, nodeResource->transformResourceId);
        if (transform == 0) return;
        EfxTransform_EvaluateFirstAttachmentPosition(transform, attachmentPosition);
        Vec3_AddTo(&node->emissionPosition, attachmentPosition);
        break;
    case 4:
        transform = EfxTransform_Find(node->compoundKey, nodeResource->transformResourceId);
        if (transform == 0) return;
        EfxTransform_EvaluateSecondAttachmentPosition(transform, attachmentPosition);
        Vec3_AddTo(&node->emissionPosition, attachmentPosition);
        break;
    case 5:
        transform = EfxTransform_Find(node->compoundKey, nodeResource->transformResourceId);
        if (transform == 0) return;
        Vec3_AddTo(&node->emissionPosition, &transform->scaledMatrix.rows[3]);
        break;
    case 8:
        transform = EfxTransform_Find(node->compoundKey, nodeResource->transformResourceId);
        if (transform == 0) return;
        Mtx_SetCurrent(&transform->scaledMatrix);
        Mtx_TransformPoint(&node->emissionPosition, &node->emissionPosition);
        break;
    case 11:
        transform = EfxTransform_Find(node->compoundKey, nodeResource->transformResourceId);
        if (transform == 0) return;
        Mtx_SetCurrent(&transform->scaledMatrix);
        Mtx_TransformPoint(&node->emissionPosition, &node->emissionPosition);
        break;
    }
}
