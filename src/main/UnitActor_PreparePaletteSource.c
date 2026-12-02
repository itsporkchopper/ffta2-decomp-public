#include "types.h"
#pragma opt_propagation off
extern s32 UnitActor_PreparePaletteBuffer(void *, void *);
extern s32 UnitActor_GetSourcePalette(void *, void *, void *);

BOOL UnitActor_PreparePaletteSource(void *actorManager, void *actor)
{
    u32 sourcePalette;
    BOOL hasSourceBytes;
    if (UnitActor_PreparePaletteBuffer(actorManager, actor) == 0) {
        return 0;
    }
    hasSourceBytes = UnitActor_GetSourcePalette(actorManager, actor, &sourcePalette) == 0 ? 0 : (hasSourceBytes = 0, 1);
    return hasSourceBytes;
}
