#include "types.h"
#include "unit_actor.h"

extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_GetProperty(void *unit, u32 k);
extern u32 UnitActor_GetSourcePalette(void *manager, void *n, u32 *out);
extern u32 Mem_AllocHeap6(u32 a, u32 b);
extern void UnitActor_RebuildPaletteBuffer(void *manager, void *n);
extern void UnitActor_BindPaletteOverrideThunk(void *n);

static inline BOOL chk(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0;
}

u32 UnitActor_PreparePaletteBuffer(void *actorManager, UnitActor *actor)
{
    u32 sourcePalette;
    u32 result = 1;
    u32 paletteSizeBytes, paletteData;
    if (chk(actor)) return 1;
    paletteSizeBytes = UnitActor_GetSourcePalette(actorManager, actor, &sourcePalette);
    if (paletteSizeBytes == 0) return 0;
    if (actor->paletteBuffer == 0) {
        actor->paletteByteCount = paletteSizeBytes;
        paletteData = sourcePalette;
        actor->sourcePalette = paletteData;
        actor->paletteBuffer = Mem_AllocHeap6(paletteSizeBytes, paletteData);
        actor->unk_f4 |= 0x40;
    } else if (actor->paletteByteCount = paletteSizeBytes, actor->sourcePalette != sourcePalette) {
        actor->sourcePalette = sourcePalette;
        actor->unk_f4 |= 0x40;
        result |= 2;
    }
    if (actor->paletteByteCount != 0) {
        UnitActor_RebuildPaletteBuffer(actorManager, actor);
        UnitActor_BindPaletteOverrideThunk(actor);
    }
    return result;
}
