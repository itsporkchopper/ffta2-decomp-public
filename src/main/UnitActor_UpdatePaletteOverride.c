#include "types.h"
#include "unit_actor.h"

extern s32 UnitActor_ArePaletteUpdatesEnabled(UnitActor *);
extern void UnitActor_BindPaletteOverride(UnitActor *);
extern void *UnitActor_GetUnit(UnitActor *);
extern void BattleEffect_RequestActorPaletteRefresh(void *, void *, u32);

void UnitActor_UpdatePaletteOverride(UnitActor *actor)
{
    if (UnitActor_ArePaletteUpdatesEnabled(actor) != 0) {
        UnitActor_BindPaletteOverride(actor);
    } else {
        BattleEffect_RequestActorPaletteRefresh(UnitActor_GetUnit(actor), (void *)actor->paletteBuffer, actor->paletteByteCount);
    }
}
