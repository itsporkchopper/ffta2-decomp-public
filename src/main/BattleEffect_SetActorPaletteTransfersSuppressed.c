#include "types.h"
extern u32 data_0211db74;
void BattleEffect_SetActorPaletteTransfersSuppressed(s32 a)
{
    u32 v;
    if (a == 0) { v = 1; } else { v = 0; }
    data_0211db74 = v;
}
