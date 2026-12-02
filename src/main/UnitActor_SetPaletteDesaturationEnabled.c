#include "types.h"
#include "unit_actor.h"
extern void UnitActor_RebuildPaletteBuffer();
void UnitActor_SetPaletteDesaturationEnabled(void *manager, UnitActor *actor, s32 enabled)
{
    actor->paletteEffectMode = (enabled != 0);
    UnitActor_RebuildPaletteBuffer(manager, actor);
}
