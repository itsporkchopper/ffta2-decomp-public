#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_RebuildPaletteEffects(u8 *self);

void Battle_RebuildActorPaletteEffects(void)
{
    UnitActorManager_RebuildPaletteEffects((u8 *)&Battle_GetContext()->actorManager);
}
