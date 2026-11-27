#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E gEfxFirstLoadRequestInUse[];
BOOL Efx_IsLoadRequestFree(u32 i)
{
    return gEfxFirstLoadRequestInUse[i].a == 0;
}
