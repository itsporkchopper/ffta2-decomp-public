#include "types.h"
extern struct { u32 pad[2]; u32 n; } gBattleControl;
BOOL Battle_IsActorPaletteEffectWaitGateClear(void)
{
    return gBattleControl.n == 0;
}
