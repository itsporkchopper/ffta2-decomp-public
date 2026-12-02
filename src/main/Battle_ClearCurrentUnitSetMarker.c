#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_ClearCurrentUnitSetMarker(void)
{
    Battle_GetContext()->battleFlags &= ~0x40;
}
