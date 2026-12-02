#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_ClearPendingCurrentUnitSet(void)
{
    Battle_GetContext()->battleFlags &= ~0x20;
}
