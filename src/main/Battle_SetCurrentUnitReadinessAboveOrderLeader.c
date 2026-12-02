#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_SetUnitReadinessAboveOrderLeader(s32);
void Battle_SetCurrentUnitReadinessAboveOrderLeader(s32 unit)
{
    if (Battle_GetContext() != 0) Battle_GetContext()->currentUnit = 0;
    Battle_SetUnitReadinessAboveOrderLeader(unit);
    if (Battle_GetContext() == 0) return;
    Battle_GetContext()->currentUnit = unit;
}
