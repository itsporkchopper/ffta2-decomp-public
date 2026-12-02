#include "battle_action.h"
extern UnitAiTileIndexList *Battle_GetAiTargetTileIndexList(UnitAiRuntime *aiContext);
#pragma opt_strength_reduction off
s32 Battle_HasAiTargetTileIndex(UnitAiRuntime *aiContext, u32 tileIndex)
{
    UnitAiTileIndexList *targetTileIndexList = Battle_GetAiTargetTileIndexList(aiContext);
    s32 i = 0;
    goto cond;
body:
    if (tileIndex == targetTileIndexList->tileIndices[i]) return 1;
    i++;
cond:
    if (i < ((volatile UnitAiTileIndexList *)targetTileIndexList)->tileCount) goto body;
    return 0;
}
