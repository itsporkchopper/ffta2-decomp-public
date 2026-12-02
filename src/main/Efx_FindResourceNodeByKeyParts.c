#include "efx_resource_node.h"

EfxResourceNode *Efx_FindResourceNodeByKeyParts(s32 resourceKeyId, s32 resourceKind, s32 resourceId)
{
    EfxResourceNode *resourceNode = gEfxCurrentResourceNodeListPointerStorage->head;
    goto cond;
body:
    if (resourceNode->key.resourceKeyId == resourceKeyId
        && resourceNode->key.resourceKind == resourceKind
        && resourceNode->key.resourceId == resourceId) {
        return resourceNode;
    }
    resourceNode = resourceNode->next;
cond:
    if (resourceNode != 0) goto body;
    return 0;
}
