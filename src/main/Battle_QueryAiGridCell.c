#include "battle_action.h"
extern UnitAiGridCell *Battle_GetAiGridCellRecord(UnitAiRuntime *runtime, s32 x, s32 y);
u32 Battle_QueryAiGridCell(UnitAiRuntime *aiContext, u32 queryKind, u32 x, u32 y)
{
    UnitAiGridCell *gridCellRecord;
    switch (queryKind) {
    case 0:
        return Battle_GetAiGridCellRecord(aiContext, x, y)->primaryInfluence;
    case 1:
        return Battle_GetAiGridCellRecord(aiContext, x, y)->secondaryInfluence;
    case 2:
        gridCellRecord = Battle_GetAiGridCellRecord(aiContext, x, y);
        return gridCellRecord->secondaryInfluence - Battle_GetAiGridCellRecord(aiContext, x, y)->primaryInfluence;
    case 3:
        return Battle_GetAiGridCellRecord(aiContext, x, y)->targetTileScore;
    }
    return 0;
}
