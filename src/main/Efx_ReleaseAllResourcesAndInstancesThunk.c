#include "types.h"

extern void Efx_ReleaseAllResourcesAndInstances(void);

void Efx_ReleaseAllResourcesAndInstancesThunk(void)
{
    Efx_ReleaseAllResourcesAndInstances();
}
