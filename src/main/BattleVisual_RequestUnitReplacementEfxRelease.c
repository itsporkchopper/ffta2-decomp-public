#include "types.h"
extern s32 Efx_RequestHandleReleaseThunk(u32 handle);
s32 BattleVisual_RequestUnitReplacementEfxRelease(u32 handle)
{
    return Efx_RequestHandleReleaseThunk(handle);
}
