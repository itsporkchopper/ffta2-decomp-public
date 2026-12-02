#include "efx_resource_node.h"

void Efx_UnlinkAndDestroyResourceByKey(EfxResourceKey *resourceKey)
{
    EfxResourceNode *resourceNode = Efx_FindResourceNodeByKey(resourceKey);
    if (resourceNode == 0) return;
    if (resourceNode->prev != 0) resourceNode->prev->next = resourceNode->next;
    else gEfxCurrentResourceNodeListPointerStorage->head = resourceNode->next;
    if (resourceNode->next != 0) resourceNode->next->prev = resourceNode->prev;
    else gEfxCurrentResourceNodeListPointerStorage->tail = resourceNode->prev;
    Efx_DestroyResourceNode(resourceNode);
}
