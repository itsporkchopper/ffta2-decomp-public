#include "efx_resource_node.h"

void Efx_ReleaseAllResourceNodes(void)
{
    goto cond;
body:
    Efx_UnlinkAndDestroyResourceNode(gEfxCurrentResourceNodeListPointerStorage->head);
cond:
    if (gEfxCurrentResourceNodeListPointerStorage->head != 0) goto body;
}
