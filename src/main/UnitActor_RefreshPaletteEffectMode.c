#include "unit_data.h"
#include "unit_actor.h"

extern void *UnitActor_GetUnit(UnitActor *actor);
extern s32 Unit_TestFlag(void *unit, s32 flagIndex);
extern void MI_CpuCopy8();
extern void UnitActor_BindPaletteOverride(UnitActor *actor);

void UnitActor_RefreshPaletteEffectMode(UnitActor *actor)
{
    s32 flagIndex = 0;
    UnitFlagRecord *flagData;
    actor->flags &= ~0x200;
    actor->paletteEffectMode = 0;
    goto cond;
body:
    if (Unit_TestFlag(UnitActor_GetUnit(actor), flagIndex) != 0) {
        flagData = SystemData_GetUnitFlagRecord(flagIndex);
        if (flagData->paletteEffectMode != 0) {
            actor->paletteEffectMode = flagData->paletteEffectMode;
            goto done;
        }
    }
    flagIndex++;
cond:
    if (flagIndex < 0x49) goto body;
done:
    if (actor->paletteBuffer != 0 && actor->sourcePalette != 0) {
        MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteByteCount);
        UnitActor_BindPaletteOverride(actor);
    }
}
