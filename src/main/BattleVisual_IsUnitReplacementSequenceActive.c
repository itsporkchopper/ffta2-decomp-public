#include "types.h"
extern u32 Efx_IsHandleSequenceTagOneActive(u32 handle);
s32 BattleVisual_IsUnitReplacementSequenceActive(u32 handle)
{
    return Efx_IsHandleSequenceTagOneActive(handle);
}
