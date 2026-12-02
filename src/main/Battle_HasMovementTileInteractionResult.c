#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
BOOL Battle_HasMovementTileInteractionResult(void)
{
    return (Battle_GetContext()->battleFlags & 4) != 0;
}
