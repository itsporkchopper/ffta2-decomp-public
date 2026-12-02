#include "types.h"
#include "efx_element.h"
#pragma opt_propagation off
EfxActorPaletteRecord *BattleEffect_FindActorPaletteRecord(EfxActorPaletteElement *element, u32 key)
{
    u8 i = 0; u32 k;
    goto cond;
body:
    k = (u32)((EfxActorPaletteRecord *)element->actorPalettes)[i].actor; if (k == key) return &((EfxActorPaletteRecord *)element->actorPalettes)[i];
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
