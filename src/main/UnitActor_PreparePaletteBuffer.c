#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetProperty(void *o, u32 k);
extern u32 UnitActor_GetSourcePalette(void *s, void *n, u32 *out);
extern u32 Mem_AllocHeap6(u32 a, u32 b);
extern void UnitActor_RebuildPaletteBuffer(void *s, void *n);
extern void UnitActor_BindPaletteOverrideThunk(void *n);

typedef struct {
    u8 pad[0xe4];
    u32 paletteBuffer;
    u32 sourcePalette;
    u16 paletteSizeBytes;
    u8 pad2[0xf4 - 0xee];
    u8 f4;
} N;

static inline BOOL chk(void *n)
{
    return (Unit_GetProperty(UnitActor_GetUnit(n), 8) & 0x20) != 0;
}

u32 UnitActor_PreparePaletteBuffer(void *manager, N *actor)
{
    u32 sourcePalette;
    u32 ret = 1;
    u32 paletteSizeBytes, paletteData;
    if (chk(actor)) return 1;
    paletteSizeBytes = UnitActor_GetSourcePalette(manager, actor, &sourcePalette);
    if (paletteSizeBytes == 0) return 0;
    if (actor->paletteBuffer == 0) {
        actor->paletteSizeBytes = paletteSizeBytes;
        paletteData = sourcePalette;
        actor->sourcePalette = paletteData;
        actor->paletteBuffer = Mem_AllocHeap6(paletteSizeBytes, paletteData);
        actor->f4 |= 0x40;
    } else if (actor->paletteSizeBytes = paletteSizeBytes, actor->sourcePalette != sourcePalette) {
        actor->sourcePalette = sourcePalette;
        actor->f4 |= 0x40;
        ret |= 2;
    }
    if (actor->paletteSizeBytes != 0) {
        UnitActor_RebuildPaletteBuffer(manager, actor);
        UnitActor_BindPaletteOverrideThunk(actor);
    }
    return ret;
}
