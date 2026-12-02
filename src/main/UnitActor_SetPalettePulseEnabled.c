#include "types.h"
#include "unit_actor.h"

extern void MI_CpuCopy8(u32 source, u32 destination, u32 byteCount);
extern void UnitActor_BindPaletteOverride(void *actor);
extern void UnitActor_UpdatePaletteEffects(void *actor, u32 tintStrength);

void UnitActor_SetPalettePulseEnabled(UnitActor *actor, u32 enabled)
{
    u32 paletteBuffer, sourcePalette;
    if (enabled != 0) {
        actor->flags |= 0x80;
        return;
    }
    actor->flags &= ~0x80;
    paletteBuffer = actor->paletteBuffer;
    if (paletteBuffer == 0 || (sourcePalette = actor->sourcePalette) == 0) return;
    if (actor->paletteEffectMode != 1) {
        MI_CpuCopy8(sourcePalette, paletteBuffer, actor->paletteByteCount);
        UnitActor_BindPaletteOverride(actor);
        return;
    }
    UnitActor_UpdatePaletteEffects(actor, 0x1f);
}
