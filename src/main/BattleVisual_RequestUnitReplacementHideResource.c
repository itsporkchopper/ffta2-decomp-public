#include "types.h"
extern s32 Efx_RequestUnitHideSequenceResource(void);
s32 BattleVisual_RequestUnitReplacementHideResource(void)
{
    return Efx_RequestUnitHideSequenceResource();
}
