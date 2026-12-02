#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_SetCurrentUnit(u32 unitAddress)
{
    Battle_GetContext()->currentUnit = unitAddress;
    Battle_GetContext()->battleFlags |= 0x60;
}
