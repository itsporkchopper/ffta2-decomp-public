#include "battle_context.h"
#include "unit_actor.h"
typedef struct { u8 pad : 3; u8 f : 1; } F;
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
u32 UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(u32 unit, u8 *out)
{
    UnitActor *unitActor;
    unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    *out = 0;
    if (unitActor == 0) return 0;
    if (((F *)((u8 *)&Battle_GetContext()->actorManager.unk_26ad))->f) *out = 0x1f; else *out = 0;
    return unitActor->paletteEffectMode;
}
