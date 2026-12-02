#include "battle_context.h"

extern BattleContext *Battle_GetContext(void);

u32 Battle_GetContextUnit(void)
{
    return Battle_GetContext()->currentUnit;
}
