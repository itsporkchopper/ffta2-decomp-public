#include "types.h"
typedef struct { u32 sizeBytes, b, c, d; } E;
extern E data_021298e0[];
u32 Efx_GetLoadSize(u32 requestIndex)
{
    return data_021298e0[requestIndex].sizeBytes;
}
