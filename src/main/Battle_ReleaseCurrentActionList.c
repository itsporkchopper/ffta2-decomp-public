#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_ReleaseActionList(u32);
void Battle_ReleaseCurrentActionList(void)
{
    if (Battle_GetContext() == 0) return;
    if (Battle_GetContext()->currentActionList == 0) return;
    Battle_ReleaseActionList(Battle_GetContext()->currentActionList);
    Battle_GetContext()->currentActionList = 0;
}
