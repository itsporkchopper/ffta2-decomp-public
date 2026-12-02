#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_SetDrawViewRoll(u32 rollAngleIndex)
{
    if (Battle_GetContext() == 0) return;
    Battle_GetContext()->drawViewRollAngleIndex = rollAngleIndex;
}
