#include "types.h"

typedef struct {
    u8 pad[0x30];
    u8 lo : 2;
    u8 mode : 2;
    u8 hi : 4;
} O;

extern u8 *EfxAux_ReadVectorComponentTrack(void *, u8 *);

u8 *EfxAux_ReadVectorCurve(O *o, u8 *src)
{
    o->mode = 2;
    src = EfxAux_ReadVectorComponentTrack(o, src);
    src = EfxAux_ReadVectorComponentTrack((u8 *)o + 0x10, src);
    return EfxAux_ReadVectorComponentTrack((u8 *)o + 0x20, src);
}
