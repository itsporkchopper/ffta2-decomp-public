#include "types.h"
#include "unit_actor.h"

extern u32 UnitActor_GetSourcePalette(u32 manager, void *actor, u32 *out);

u32 UnitActor_GetPaletteData(u32 actorManager, UnitActor *actor, u32 *paletteDataOut)
{
    u32 paletteBuffer;
    if (actor->paletteEffectMode != 1 || (paletteBuffer = actor->paletteBuffer) == 0) {
        return UnitActor_GetSourcePalette(actorManager, actor, paletteDataOut);
    }
    *paletteDataOut = paletteBuffer;
    return actor->paletteByteCount;
}
