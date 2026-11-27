#include "types.h"
extern s32 Efx_RequestHandleReleaseThunk();
s32 BattleVisual_RequestUnitReplacementEfxRelease(void)
{
    return Efx_RequestHandleReleaseThunk();
}
