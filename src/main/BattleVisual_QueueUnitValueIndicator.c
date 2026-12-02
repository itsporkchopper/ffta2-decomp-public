#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 EventScript_GetSceneMode(void);
static inline BOOL chk(void) { return EventScript_GetSceneMode() == 0x10; }
extern void UnitActor_GetRenderPositionByUnit(s32 unit, s16 *renderPositionOut);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void BattleVisual_EnqueueUnitIndicator(u8 *displayContext, s16 *positionWords, u16 numericValue, u8 indicatorKind, u8 animationVariantId, u8 displayKey);

void BattleVisual_QueueUnitValueIndicator(s32 unit, s32 value, s32 c, s32 d)
{
    s16 positionWords[4];
    BattleContext *battleContext;
    s32 animationVariantId, indicatorKind;
    if (chk()) return;
    UnitActor_GetRenderPositionByUnit(unit, positionWords);
    positionWords[1] -= 0x20;
    animationVariantId = (c != 0) ? 1 : 0;
    indicatorKind = (d != 0) ? 1 : 0;
    battleContext = Battle_GetContext();
    BattleVisual_EnqueueUnitIndicator(battleContext->displayRuntime, positionWords, value, indicatorKind, animationVariantId, Unit_GetProperty(unit, 2));
}
