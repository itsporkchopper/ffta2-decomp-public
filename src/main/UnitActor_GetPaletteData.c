#include "types.h"

extern u32 UnitActor_GetSourcePalette(u32 a, void *o, u32 *out);

typedef struct {
    u8 pad[0xd8];
    u16 paletteEffectMode;
    u8 pad2[0xe4 - 0xda];
    u32 paletteBuffer;
    u8 pad3[0xec - 0xe8];
    u16 paletteByteCount;
} ActorPaletteAccess;

u32 UnitActor_GetPaletteData(u32 manager, ActorPaletteAccess *actor, u32 *out)
{
    u32 paletteBuffer;
    if (actor->paletteEffectMode != 1 || (paletteBuffer = actor->paletteBuffer) == 0) {
        return UnitActor_GetSourcePalette(manager, actor, out);
    }
    *out = paletteBuffer;
    return actor->paletteByteCount;
}
