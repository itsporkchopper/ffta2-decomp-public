#include "types.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);
extern u32 UnitActor_GetSourcePalette(void *o, void *n, u32 *out);
extern void UnitActor_RebuildPaletteBuffer(void *o, void *n);
extern void UnitActor_BindPaletteOverrideThunk(void *n);

typedef struct ActorListNodeAccess {
    struct ActorListNodeAccess *next;
    u8 pad[0xe8 - 4];
    u32 sourcePalette;
} ActorListNodeAccess;

void UnitActorManager_SetPaletteUpdatesWithRefresh(u8 *manager, u32 enabled)
{
    u32 sourcePalette;
    u32 *sourcePaletteOut;
    ActorListNodeAccess *actor;
    actor = *(ActorListNodeAccess **)(manager + 0x25a0);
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
