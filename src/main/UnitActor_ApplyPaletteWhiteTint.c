#include "types.h"

typedef struct ActorPaletteAccess {
    u8 pad[0xd8];
    u16 paletteEffectMode;
    u16 actorFlags;
    u8 padd[8];
    void *paletteBuffer;
    void *sourcePalette;
    u16 paletteByteCount;
} ActorPaletteAccess;

extern void UnitActor_UpdatePaletteEffects(ActorPaletteAccess *, s32);
extern void Palette_AddTint(void *, void *, s32, void *, s32);
extern void UnitActor_UpdatePaletteOverride(ActorPaletteAccess *);

void UnitActor_ApplyPaletteWhiteTint(ActorPaletteAccess *actor, void *tintStrength)
{
    void *sourcePalette = actor->sourcePalette;
    if (actor->paletteEffectMode == 1) {
        actor->actorFlags &= ~0x200;
        UnitActor_UpdatePaletteEffects(actor, 0x1f);
        sourcePalette = actor->paletteBuffer;
    }
    Palette_AddTint(actor->paletteBuffer, sourcePalette, 0x7fff, tintStrength, actor->paletteByteCount >> 1);
    UnitActor_UpdatePaletteOverride(actor);
}
