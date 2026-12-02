#include "types.h"
#include "unit_actor.h"

extern void UnitActor_UpdatePaletteEffects(UnitActor *, s32);
extern void Palette_AddTint(void *, void *, s32, void *, s32);
extern void UnitActor_UpdatePaletteOverride(UnitActor *);

void UnitActor_ApplyPaletteWhiteTint(UnitActor *actor, void *tintStrength)
{
    void *sourcePalette = (void *)actor->sourcePalette;
    if (actor->paletteEffectMode == 1) {
        actor->flags &= ~0x200;
        UnitActor_UpdatePaletteEffects(actor, 0x1f);
        sourcePalette = (void *)actor->paletteBuffer;
    }
    Palette_AddTint((void *)actor->paletteBuffer, sourcePalette, 0x7fff, tintStrength, actor->paletteByteCount >> 1);
    UnitActor_UpdatePaletteOverride(actor);
}
