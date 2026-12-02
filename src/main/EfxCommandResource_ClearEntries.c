#include "efx_sequence_resource.h"

void EfxCommandResource_ClearEntries(EfxCommandResource *resource)
{
    EfxCommandResource_Reset(resource, 0);
}
