#include "types.h"
#pragma opt_propagation off

extern void Palette_PulseTint(u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_BindPaletteOverride(void *o);
extern void UnitActor_ResetPaletteBuffer(void *o, u32 b, u32 x);
extern void UnitActor_UpdatePaletteOverride(void *o);
extern void Palette_TintByGrayLevelToRgb31G10B0(u32 a, u32 b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb20G31B10(u32 a, u32 b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb20G10B31(u32 a, u32 b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb31G20B10(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);

typedef struct {
    u8 pad[0xd8];
    u16 paletteEffectMode;
    u16 actorFlags;
    u8 pad2[0xe4 - 0xdc];
    u32 paletteBuffer;
    u32 sourcePalette;
    u16 paletteByteCount;
} ActorPaletteAccess;

void UnitActor_UpdatePaletteEffects(ActorPaletteAccess *actor, u32 tintStrength)
{
    u32 paletteBuffer;
    u32 b;
    u32 colorCount;
    u32 paletteByteCount;
    u32 paletteEffectMode;
    paletteBuffer = actor->paletteBuffer;
    b = tintStrength;
    if (paletteBuffer == 0 || (b = actor->sourcePalette) == 0) return;
    if (actor->actorFlags & 0x80) {
        colorCount = (u16)((s32)actor->paletteByteCount >> 1);
        if (colorCount != 0) {
            Palette_PulseTint(paletteBuffer, b, colorCount, 0x7fff);
            UnitActor_BindPaletteOverride(actor);
            actor->actorFlags &= ~0x200;
        }
    } else if (!(actor->actorFlags & 0x200)) {
        paletteByteCount = actor->paletteByteCount;
        paletteEffectMode = actor->paletteEffectMode;
        colorCount = (paletteByteCount << 15) >> 16;
        switch (paletteEffectMode) {
        case 1:
            if (colorCount == 0) break;
            UnitActor_ResetPaletteBuffer(actor, b, tintStrength);
            UnitActor_UpdatePaletteOverride(actor);
            actor->actorFlags |= 0x200;
            break;
        case 2:
            if (colorCount == 0) break;
            Palette_TintByGrayLevelToRgb31G10B0(paletteBuffer, b, tintStrength, colorCount);
            UnitActor_UpdatePaletteOverride(actor);
            break;
        case 3:
            if (colorCount == 0) break;
            Palette_TintByGrayLevelToRgb20G31B10(paletteBuffer, b, tintStrength, colorCount);
            UnitActor_UpdatePaletteOverride(actor);
            break;
        case 4:
            if (colorCount == 0) break;
            Palette_TintByGrayLevelToRgb20G10B31(paletteBuffer, b, tintStrength, colorCount);
            UnitActor_UpdatePaletteOverride(actor);
            break;
        case 5:
            if (colorCount == 0) break;
            Palette_TintByGrayLevelToRgb31G20B10(paletteBuffer, b, tintStrength, colorCount);
            UnitActor_UpdatePaletteOverride(actor);
            break;
        default:
            MI_CpuCopy8(b, paletteBuffer, paletteByteCount);
            UnitActor_UpdatePaletteOverride(actor);
            actor->actorFlags |= 0x200;
            break;
        }
    }
    actor->actorFlags &= ~0x2000;
}
