#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_ClearArrowFrameAndInstances(void);
extern s32 BattleVisual_GetArrowDirectionBetweenPoints(u32, u32, u32, u32);
extern void BattleVisual_LoadArrowFrame(u8 *, s32, u32, u32);
void Battle_LoadArrowFrameFromWorldPositions(u32 startWorldX, u32 startWorldZ, u32 endWorldX, u32 endWorldZ, u32 useUnspecifiedDirection, u32 yieldTask)
{
    s32 arrowDirection;
    Battle_ClearArrowFrameAndInstances();
    if (useUnspecifiedDirection != 0) {
        arrowDirection = -1;
    } else {
        arrowDirection = BattleVisual_GetArrowDirectionBetweenPoints(startWorldX, startWorldZ, endWorldX, endWorldZ);
    }
    {
        BattleContext *battleContext = Battle_GetContext();
        BattleVisual_LoadArrowFrame((u8 *)&battleContext->arrowCards, arrowDirection, yieldTask, *(u32 *)((u8 *)Battle_GetContext()->actorManager.frameSequenceState.frameRuntime + 8));
    }
}
