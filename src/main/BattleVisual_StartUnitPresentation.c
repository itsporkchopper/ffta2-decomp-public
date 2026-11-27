#include "types.h"
extern void BattleVisual_StartUnitPresentationTask(u32, u32);
void BattleVisual_StartUnitPresentation(u32 a)
{
    BattleVisual_StartUnitPresentationTask(a, 0);
}
