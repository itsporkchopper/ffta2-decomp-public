#include "types.h"
extern s32 Efx_IsHandleSequenceTagOneActive();
s32 BattleVisual_IsUnitReplacementSequenceActive(void)
{
    return Efx_IsHandleSequenceTagOneActive();
}
