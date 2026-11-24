#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298e4[];
u32 Efx_GetLoadBuffer(u32 i)
{
    return data_021298e4[i].a;
}
