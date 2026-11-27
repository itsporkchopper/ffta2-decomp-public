#include "types.h"

extern void EfxAux_ReleaseScalarTrack(void *);

void EfxAux_ReleaseColorCurve(u8 *o)
{
    if (o == 0) {
        return;
    }
    EfxAux_ReleaseScalarTrack(o);
    EfxAux_ReleaseScalarTrack(o + 0x10);
    EfxAux_ReleaseScalarTrack(o + 0x20);
    EfxAux_ReleaseScalarTrack(o + 0x30);
}
