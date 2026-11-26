#include "types.h"

extern s32 Efx_IsHandleFinishedOrAbsent(u32 a);

s32 BattleVisual_IsTrackedUnitEffectFinishedOrAbsent(u32 a)
{
    return Efx_IsHandleFinishedOrAbsent(a);
}
