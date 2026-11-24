#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298dc[];
BOOL Efx_IsLoadRequestFree(u32 i)
{
    return data_021298dc[i].a == 0;
}
