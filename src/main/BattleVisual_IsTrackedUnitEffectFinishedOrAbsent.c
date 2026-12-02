#include "types.h"

extern s32 Efx_IsHandleFinishedOrAbsent(u32 effectHandle);

s32 BattleVisual_IsTrackedUnitEffectFinishedOrAbsent(u32 effectHandle)
{
    return Efx_IsHandleFinishedOrAbsent(effectHandle);
}
