#include "types.h"

extern void EfxAux_ReleaseVectorComponentTrack(void *);

void EfxAux_ReleaseVectorCurve(u8 *p)
{
    if (p == 0) return;
    EfxAux_ReleaseVectorComponentTrack(p);
    EfxAux_ReleaseVectorComponentTrack(p + 0x10);
    EfxAux_ReleaseVectorComponentTrack(p + 0x20);
}
