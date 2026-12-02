#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_SetMovementTileInteractionResult(s32 interactionsStarted)
{
    if (interactionsStarted != 0) {
        Battle_GetContext()->battleFlags |= 4;
    } else {
        Battle_GetContext()->battleFlags &= ~4;
    }
}
