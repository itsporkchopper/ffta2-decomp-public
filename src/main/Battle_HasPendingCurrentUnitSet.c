#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
BOOL Battle_HasPendingCurrentUnitSet(void)
{
    return (Battle_GetContext()->battleFlags & 0x20) != 0;
}
