#include "types.h"
#include "unit_actor.h"

extern void MI_CpuCopy8(u32 source, u32 destination, u32 byteCount);
extern void UnitActor_UpdatePaletteEffects(void *actor, u32 tintStrength);

typedef struct {
    u8 pad[0x6ad];
    u8 f0 : 1;
    u8 paletteEffectsDisabled : 1;
    u8 f2 : 1;
    u8 tintStrengthFull : 1;
} ManagerPaletteFlagsAccess;

static inline BOOL nof(u8 *manager)
{
    return ((volatile ManagerPaletteFlagsAccess *)(manager + 0x2000))->paletteEffectsDisabled == 0;
}

void UnitActor_RebuildPaletteBuffer(u8 *manager, UnitActor *actor)
{
    u32 tintStrength;
    if (nof(manager) || actor->paletteEffectMode == 1) {
        if ((actor->flags & 0x2080) != 0 || actor->paletteEffectMode == 1) {
            tintStrength = ((ManagerPaletteFlagsAccess *)(manager + 0x2000))->tintStrengthFull ? 0x1f : 0;
            MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteByteCount);
            actor->flags &= ~0x200;
            UnitActor_UpdatePaletteEffects(actor, (u8)tintStrength);
            return;
        }
        MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteByteCount);
        return;
    }
    MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteByteCount);
}
