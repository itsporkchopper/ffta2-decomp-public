#include "battle_action.h"

extern s32 Battle_CompareAiTileCandidatesByMode(UnitAiPositionCandidate *leftCandidate, UnitAiPositionCandidate *rightCandidate, u32 mode, UnitAiRuntime *aiContext);

s32 Battle_CompareAiTileCandidatesBySecondaryMode(UnitAiPositionCandidate *leftCandidate, UnitAiPositionCandidate *rightCandidate)
{
    return Battle_CompareAiTileCandidatesByMode(leftCandidate, rightCandidate, gBattleCurrentUnitAiRuntime[0]->secondarySortMode, gBattleCurrentUnitAiRuntime[0]);
}
