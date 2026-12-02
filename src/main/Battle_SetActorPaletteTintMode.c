#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActorManager_SetPaletteTintMode(u8 *, u32);
void Battle_SetActorPaletteTintMode(u32 paletteTintMode)
{
    UnitActorManager_SetPaletteTintMode((u8 *)&Battle_GetContext()->actorManager, paletteTintMode);
}
