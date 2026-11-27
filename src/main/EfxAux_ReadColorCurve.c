#include "types.h"

extern u8 *EfxAux_ReadScalarTrack(void *, u8 *);

u8 *EfxAux_ReadColorCurve(u8 *o, u8 *src)
{
    src = EfxAux_ReadScalarTrack(o, src);
    src = EfxAux_ReadScalarTrack(o + 0x10, src);
    src = EfxAux_ReadScalarTrack(o + 0x20, src);
    return EfxAux_ReadScalarTrack(o + 0x30, src);
}
