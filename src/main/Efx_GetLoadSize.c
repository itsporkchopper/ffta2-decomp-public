#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298e0[];
u32 Efx_GetLoadSize(u32 i)
{
    return data_021298e0[i].a;
}
