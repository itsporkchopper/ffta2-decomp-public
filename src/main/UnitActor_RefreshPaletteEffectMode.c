#include "types.h"

typedef struct ActorPaletteAccess {
    u8 pad0[0xd8];
    u16 paletteEffectMode;
    u16 actorFlags;
    u8 pad1[8];
    void *paletteBuffer;
    void *sourcePalette;
    u16 paletteByteCount;
} ActorPaletteAccess;

extern void *UnitActor_GetUnit(ActorPaletteAccess *o);
extern s32 Unit_TestFlag(void *a, s32 i);
extern u8 *SystemData_GetUnitFlagRecord(s32 i);
extern void MI_CpuCopy8();
extern void UnitActor_BindPaletteOverride(ActorPaletteAccess *o);

void UnitActor_RefreshPaletteEffectMode(ActorPaletteAccess *actor)
{
    s32 i = 0;
    u8 *flagData;
    actor->actorFlags &= ~0x200;
    actor->paletteEffectMode = 0;
    goto cond;
body:
    if (Unit_TestFlag(UnitActor_GetUnit(actor), i) != 0) {
        flagData = SystemData_GetUnitFlagRecord(i);
        if (flagData[1] != 0) {
            actor->paletteEffectMode = flagData[1];
            goto done;
        }
    }
    i++;
cond:
    if (i < 0x49) goto body;
done:
    if (actor->paletteBuffer != 0 && actor->sourcePalette != 0) {
        MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteByteCount);
        UnitActor_BindPaletteOverride(actor);
    }
}
