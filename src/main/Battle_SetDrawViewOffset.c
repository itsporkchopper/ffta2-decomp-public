#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_SetDrawViewOffset(u32 offsetX, u32 offsetY)
{
    if (Battle_GetContext() == 0) return;
    Battle_GetContext()->drawViewOffsetX = offsetX;
    Battle_GetContext()->drawViewOffsetY = offsetY;
}
