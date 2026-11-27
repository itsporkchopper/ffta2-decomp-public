#include "types.h"
extern struct { u32 pad[3]; u32 n; } gBattleControl;
u32 Battle_AreActorAuxiliaryGraphicsLoaded(void)
{
    return gBattleControl.n;
}
