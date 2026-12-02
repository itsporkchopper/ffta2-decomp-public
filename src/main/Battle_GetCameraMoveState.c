#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

u8 Battle_GetCameraMoveState(void)
{
    return Battle_GetContext()->cameraMoveState;
}
