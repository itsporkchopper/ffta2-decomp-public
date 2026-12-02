#include "battle_context.h"
typedef struct { u16 a, b; } Pt;
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *, u32);
u32 UnitActor_GetRenderPositionByUnit(u32 unit, u16 *renderPositionOut)
{
    UnitActor *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    *(Pt *)renderPositionOut = *(Pt *)&unitActor->unk_3c;
    renderPositionOut[2] = unitActor->unk_40;
    return 1;
}
