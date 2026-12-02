#include "efx_node.h"
#include "efx_packed_resource.h"

u8 *EfxNode_ProcessClearCommand(u8 *payload)
{
    EfxNode_ReleaseAll();
    return payload + 2;
}
