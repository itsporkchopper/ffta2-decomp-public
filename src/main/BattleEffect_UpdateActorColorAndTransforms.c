#include "types.h"
extern u32 EfxElement_UpdateCommonState(void);
extern void BattleEffect_UpdateActorPaletteAndTransforms(u32);
u32 BattleEffect_UpdateActorColorAndTransforms(u32 a)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    BattleEffect_UpdateActorPaletteAndTransforms(a);
    return r;
}
