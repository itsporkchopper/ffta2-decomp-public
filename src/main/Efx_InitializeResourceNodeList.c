#include "efx_resource_node.h"

void Efx_InitializeResourceNodeList(void)
{
    gEfxCurrentResourceNodeListPointerStorage->head = 0;
    gEfxCurrentResourceNodeListPointerStorage->tail = 0;
    gEfxCurrentResourceNodeListPointerStorage->appendedNodeCount = 0;
    gEfxCurrentResourceNodeListPointerStorage->pad0a = 0;
}
