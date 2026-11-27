#include "types.h"

extern void Mem_FreeAny(void *);

void EfxAux_ReleaseScalarTrack(void **o)
{
    void *p;

    if (o != 0 && (p = *o) != 0) {
        Mem_FreeAny(p);
        *o = 0;
    }
}
