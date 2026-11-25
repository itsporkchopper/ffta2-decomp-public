#include "types.h"
extern void UnitActor_RebuildPaletteBuffer();
typedef struct { u8 p[0xd8]; u16 paletteEffectMode; } ActorPaletteModeAccess;
void UnitActor_SetPaletteDesaturationEnabled(void *manager, ActorPaletteModeAccess *actor, s32 enabled)
{
    actor->paletteEffectMode = (enabled != 0);
    UnitActor_RebuildPaletteBuffer(manager, actor);
}
