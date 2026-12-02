#include "efx_load_request.h"

u32 Efx_GetLoadSize(u32 requestIndex)
{
    return gEfxFirstLoadRequestInUse[requestIndex].sizeBytes;
}
