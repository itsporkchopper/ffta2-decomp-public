#include "types.h"
typedef struct { u32 buffer, b, c, d; } E;
extern E gEfxFirstLoadRequestBuffer[];
u32 Efx_GetLoadBuffer(u32 requestIndex)
{
    return gEfxFirstLoadRequestBuffer[requestIndex].buffer;
}
