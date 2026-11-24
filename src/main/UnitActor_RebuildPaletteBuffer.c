#include "types.h"

extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void UnitActor_UpdatePaletteEffects(void *n, u32 x);

typedef struct {
    u8 pad[0x6ad];
    u8 f0 : 1;
    u8 fa : 1;
    u8 f2 : 1;
    u8 fb : 1;
} ManagerPaletteFlagsAccess;

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u16 actorFlags;
    u8 pad2[0xe4 - 0xdc];
    u32 paletteBuffer;
    u32 paletteSource;
    u16 paletteByteCount;
} ActorPaletteAccess;

static inline BOOL nof(u8 *manager)
{
    return ((volatile ManagerPaletteFlagsAccess *)(manager + 0x2000))->fa == 0;
}

void UnitActor_RebuildPaletteBuffer(u8 *manager, ActorPaletteAccess *actor)
{
    u32 x;
    if (nof(manager) || actor->d8 == 1) {
        if ((actor->actorFlags & 0x2080) != 0 || actor->d8 == 1) {
            x = ((ManagerPaletteFlagsAccess *)(manager + 0x2000))->fb ? 0x1f : 0;
            MI_CpuCopy8(actor->paletteSource, actor->paletteBuffer, actor->paletteByteCount);
            actor->actorFlags &= ~0x200;
            UnitActor_UpdatePaletteEffects(actor, (u8)x);
            return;
        }
        MI_CpuCopy8(actor->paletteSource, actor->paletteBuffer, actor->paletteByteCount);
        return;
    }
    MI_CpuCopy8(actor->paletteSource, actor->paletteBuffer, actor->paletteByteCount);
}
