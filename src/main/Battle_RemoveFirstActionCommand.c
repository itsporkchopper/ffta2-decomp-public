#include "battle_context.h"
extern u32 List_Remove(u32, u32);
void Battle_RemoveFirstActionCommand(BattleContext *battleContext)
{
    BattleActionCommand *actionCommand = battleContext->actionCommandQueue;
    if (actionCommand == 0) return;
    actionCommand->flags = 0;
    battleContext->actionCommandQueue = (BattleActionCommand *)List_Remove((u32)battleContext->actionCommandQueue, (u32)battleContext->actionCommandQueue);
}
