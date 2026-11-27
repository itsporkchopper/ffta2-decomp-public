#include "types.h"

extern void Efx_RequestMagicResource(u32, u32);

void BattleVisual_RequestUnitPairEffectResourceMode3(void)
{
    Efx_RequestMagicResource(0xa7, 3);
}
