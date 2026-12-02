#include "battle_action.h"
extern UnitAiTileIndexList *Battle_GetAiTargetTileIndexList(UnitAiRuntime *aiContext);
u32 Array_GetSortedGridCoordinates(UnitAiRuntime *aiContext, s32 i, u8 *tileXOut, u8 *tileYOut)
{
    UnitAiTileIndexList *t = Battle_GetAiTargetTileIndexList(aiContext);
    s32 v;
    if (i >= t->tileCount) return 0;
    v = t->tileIndices[i];
    *tileYOut = v / aiContext->gridWidthTiles;
    *tileXOut = v % aiContext->gridWidthTiles;
    return 1;
}
