#include "types.h"
extern struct { u32 base; u32 rem; } gResourceHeapArena;
u32 func_02113fd4(u32 n)
{
    if (n > gResourceHeapArena.rem) return 0;
    gResourceHeapArena.rem -= n;
    return gResourceHeapArena.base + gResourceHeapArena.rem;
}
