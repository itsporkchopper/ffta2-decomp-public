#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueuePositionMove(u8 *manager, u8 *actor, s32 destinationX, s32 destinationZ, s32 duration, s32 mode);

void UnitActor_QueuePositionMoveByUnit(s32 unit, s32 destinationX, s32 destinationZ, s32 duration, s32 e)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    u8 mode;
    if (actor == 0) return;
    mode = (e != 0) ? 2 : 1;
    UnitActor_QueuePositionMove((u8 *)&Battle_GetContext()->actorManager, actor, destinationX, destinationZ, duration, mode);
}
