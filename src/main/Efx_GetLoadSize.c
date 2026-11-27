#include "types.h"
typedef struct { u32 sizeBytes, b, c, d; } E;
extern E gEfxFirstLoadRequestSize[];
u32 Efx_GetLoadSize(u32 requestIndex)
{
    return gEfxFirstLoadRequestSize[requestIndex].sizeBytes;
}
