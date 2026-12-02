#include "battle_action.h"

extern s32 Battle_CompareAiTileCandidatesByMode(UnitAiPositionCandidate *leftCandidate, UnitAiPositionCandidate *rightCandidate, u32 mode, UnitAiRuntime *aiContext);

s32 Battle_CompareAiTileCandidatesByPrimaryMode(UnitAiPositionCandidate *leftCandidate, UnitAiPositionCandidate *rightCandidate)
{
    return Battle_CompareAiTileCandidatesByMode(leftCandidate, rightCandidate, gBattleCurrentUnitAiRuntime[0]->primarySortMode, gBattleCurrentUnitAiRuntime[0]);
}
