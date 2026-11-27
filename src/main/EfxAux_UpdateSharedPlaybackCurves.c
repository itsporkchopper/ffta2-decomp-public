#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } data_02127cfc;
extern void EfxAux_UpdatePlaybackCurves(u32, u32);

void EfxAux_UpdateSharedPlaybackCurves(void)
{
    EfxAux_UpdatePlaybackCurves(data_02127cfc.p8, data_02127cfc.pc);
    EfxAux_UpdatePlaybackCurves(data_02127cfc.p0, data_02127cfc.p4);
}
