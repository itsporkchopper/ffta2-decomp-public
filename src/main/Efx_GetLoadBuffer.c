#include "types.h"
typedef struct { u32 buffer, b, c, d; } E;
extern E data_021298e4[];
u32 Efx_GetLoadBuffer(u32 requestIndex)
{
    return data_021298e4[requestIndex].buffer;
}
