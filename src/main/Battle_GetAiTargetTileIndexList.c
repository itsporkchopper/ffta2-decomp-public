#include "battle_action.h"
UnitAiTileIndexList *Battle_GetAiTargetTileIndexList(UnitAiRuntime *aiContext)
{
    return &aiContext->tileIndexLists[aiContext->tileListLevel];
}
