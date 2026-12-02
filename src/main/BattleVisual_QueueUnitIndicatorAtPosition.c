#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 EventScript_GetSceneMode(void);
static inline BOOL chk(void) { return EventScript_GetSceneMode() == 0x10; }
extern void BattleVisual_EnqueueUnitIndicator(u8 *displayContext, s32 positionWords, s32 numericValue, u8 indicatorKind, s32 animationVariantId, s32 displayKey);

void BattleVisual_QueueUnitIndicatorAtPosition(s32 indicatorKind, s32 renderPosition, s32 unitSlotCode)
{
    if (chk()) return;
    BattleVisual_EnqueueUnitIndicator(Battle_GetContext()->displayRuntime, renderPosition, 0, indicatorKind, 0, unitSlotCode);
}
