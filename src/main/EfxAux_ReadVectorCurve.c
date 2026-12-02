#include "types.h"

typedef struct {
    u8 pad[0x30];
    u8 lo : 2;
    u8 mode : 2;
    u8 hi : 4;
} EfxAuxVectorCurveView;

extern u8 *EfxAux_ReadVectorComponentTrack(void *, u8 *);

u8 *EfxAux_ReadVectorCurve(EfxAuxVectorCurveView *curve, u8 *serializedCursor)
{
    curve->mode = 2;
    serializedCursor = EfxAux_ReadVectorComponentTrack(curve, serializedCursor);
    serializedCursor = EfxAux_ReadVectorComponentTrack((u8 *)curve + 0x10, serializedCursor);
    return EfxAux_ReadVectorComponentTrack((u8 *)curve + 0x20, serializedCursor);
}
