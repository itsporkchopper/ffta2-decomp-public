#include "battle_action.h"

void Battle_ToggleAiWorkingListBank(UnitAiRuntime *aiContext)
{
    aiContext->workingListBank += 1;
    aiContext->workingListBank &= 1;
}
