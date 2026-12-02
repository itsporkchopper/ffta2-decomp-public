#include "efx_resource_node.h"

EfxResourceNode *Efx_FindResourceNodeByKey(EfxResourceKey *resourceKey)
{
    EfxResourceNode *resourceNode = gEfxCurrentResourceNodeListPointerStorage->head;
    goto cond;
body:
    if (resourceNode->key.resourceKeyId == resourceKey->resourceKeyId
        && resourceNode->key.resourceKind == resourceKey->resourceKind
        && resourceNode->key.resourceId == resourceKey->resourceId) {
        return resourceNode;
    }
    resourceNode = resourceNode->next;
cond:
    if (resourceNode != 0) goto body;
    return 0;
}
