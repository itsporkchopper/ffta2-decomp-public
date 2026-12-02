#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_BlendPalette(u8 *actor, s32 color, s32 blendWeight, s32 mode);

void UnitActor_BlendPaletteByUnit(s32 unit, s32 mode, s32 color, s32 blendWeight)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return;
    UnitActor_BlendPalette(actor, color, blendWeight, mode);
}
