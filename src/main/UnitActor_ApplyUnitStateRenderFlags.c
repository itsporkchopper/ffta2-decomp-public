#include "types.h"
#include "unit_actor.h"
extern u32 UnitActor_GetUnit(UnitActor *);
extern u32 Unit_TestFlag(u32, u32);
extern void UnitActor_SetHideMark(UnitActor *, u32);
extern void UnitActor_SetVisible(UnitActor *, u32);
extern u32 UnitActor_GetUnitFlagRenderMode(u32);
void UnitActor_ApplyUnitStateRenderFlags(UnitActor *actor)
{
    u32 unit = UnitActor_GetUnit(actor);
    u32 renderMode;
    actor->flags &= ~0x1c00;
    if (Unit_TestFlag(unit, 9) != 0 || Unit_TestFlag(unit, 0x18) != 0) {
        actor->flags |= 0x400;
    }
    if (Unit_TestFlag(unit, 0xe) != 0) {
        UnitActor_SetHideMark(actor, 1);
        UnitActor_SetVisible(actor, 0);
    }
    if (Unit_TestFlag(unit, 0xb) != 0) {
        actor->flags |= 0x100;
    } else {
        actor->flags &= ~0x100;
    }
    renderMode = UnitActor_GetUnitFlagRenderMode(unit);
    if (renderMode == 1) goto one;
    if (renderMode == 2) actor->flags |= 0x1000;
    return;
one:
    actor->flags |= 0x800;
}
