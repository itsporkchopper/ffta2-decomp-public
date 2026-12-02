#include "types.h"
#include "unit_actor.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);
extern u32 UnitActor_GetSourcePalette(void *manager, void *n, u32 *out);
extern void UnitActor_RebuildPaletteBuffer(void *manager, void *n);
extern void UnitActor_BindPaletteOverrideThunk(void *n);

void UnitActorManager_SetPaletteUpdatesWithRefresh(UnitActorManager *manager, u32 enabled)
{
    u32 sourcePalette;
    u32 *sourcePaletteOut;
    UnitActor *actor;
    actor = manager->activeActorHead;
    sourcePaletteOut = &sourcePalette;
    goto cond;
body:
    UnitActor_SetPaletteUpdatesEnabled(actor, enabled);
    if (enabled != 0) {
        if (UnitActor_GetSourcePalette(manager, actor, sourcePaletteOut) != 0) {
            actor->sourcePalette = sourcePalette;
        }
        UnitActor_RebuildPaletteBuffer(manager, actor);
        UnitActor_BindPaletteOverrideThunk(actor);
    }
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
