#include "types.h"
extern u32 gBattleEffectActorPaletteTransfersEnabled;
void BattleEffect_SetActorPaletteTransfersSuppressed(s32 a)
{
    u32 v;
    if (a == 0) { v = 1; } else { v = 0; }
    gBattleEffectActorPaletteTransfersEnabled = v;
}
