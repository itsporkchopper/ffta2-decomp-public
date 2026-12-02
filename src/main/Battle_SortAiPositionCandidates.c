#include "battle_action.h"

extern void Array_SortRecordsWithWorkspace(void *workspace, void *base, u32 recordSize, u32 recordCount, void *compare);
extern s32 Battle_CompareAiPositionCandidates(void *leftCandidate, void *rightCandidate);

void Battle_SortAiPositionCandidates(UnitAiRuntime *aiRuntime, u8 primarySortMode, u8 secondarySortMode)
{
    u8 sortWorkspace[0x68];
    aiRuntime->primarySortMode = primarySortMode;
    aiRuntime->secondarySortMode = secondarySortMode;
    Array_SortRecordsWithWorkspace(sortWorkspace, gBattleCurrentUnitAiRuntime[0]->positionCandidates, 8, gBattleCurrentUnitAiRuntime[0]->positionCandidateCount, Battle_CompareAiPositionCandidates);
}
