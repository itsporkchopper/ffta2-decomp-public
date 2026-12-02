#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_EnableCursorHeightWindow(void)
{
    Battle_GetContext()->battleFlags |= 2;
}
