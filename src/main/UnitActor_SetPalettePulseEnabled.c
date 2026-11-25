#include "types.h"

extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void UnitActor_BindPaletteOverride(void *o);
extern void UnitActor_UpdatePaletteEffects(void *o, u32 a);

typedef struct {
    u8 pad[0xd8];
    u16 paletteEffectMode;
    u16 actorFlags;
    u8 pad2[0xe4 - 0xdc];
    u32 paletteBuffer;
    u32 sourcePalette;
    u16 paletteByteCount;
} ActorPaletteAccess;

void UnitActor_SetPalettePulseEnabled(ActorPaletteAccess *actor, u32 enabled)
{
    u32 paletteBuffer, sourcePalette;
    if (enabled != 0) {
        actor->actorFlags |= 0x80;
        return;
    }
    actor->actorFlags &= ~0x80;
    paletteBuffer = actor->paletteBuffer;
    if (paletteBuffer == 0 || (sourcePalette = actor->sourcePalette) == 0) return;
    if (actor->paletteEffectMode != 1) {
        MI_CpuCopy8(sourcePalette, paletteBuffer, actor->paletteByteCount);
        UnitActor_BindPaletteOverride(actor);
        return;
    }
    UnitActor_UpdatePaletteEffects(actor, 0x1f);
}
