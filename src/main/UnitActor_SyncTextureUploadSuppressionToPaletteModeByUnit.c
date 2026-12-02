#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_SetTextureUploadOnReuseSuppressed(u8 *actor, s32 suppressed);

void UnitActor_SyncTextureUploadSuppressionToPaletteModeByUnit(s32 unit)
{
    UnitActor *h = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (h == 0) return;
    if (h->paletteEffectMode == 1) {
        UnitActor_SetTextureUploadOnReuseSuppressed((u8 *)h, 1);
    } else {
        UnitActor_SetTextureUploadOnReuseSuppressed((u8 *)h, 0);
    }
}
