#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void BattleVisual_ReleaseArrowFrame(BattleArrowCards *);
extern void MI_CpuFill8(void *, u32, u32);
void Battle_ClearArrowFrameAndInstances(void)
{
    if (Battle_GetContext()->arrowCards.frameLoaded == 0) return;
    BattleVisual_ReleaseArrowFrame(&Battle_GetContext()->arrowCards);
    MI_CpuFill8(&Battle_GetContext()->arrowCards, 0, 0x148);
}
