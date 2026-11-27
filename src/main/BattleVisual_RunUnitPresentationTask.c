#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G gBattleVisualUnitPresentationTask;
extern void BattleVisual_RunUnitPresentationSequence(void *);
void BattleVisual_RunUnitPresentationTask(void *self)
{
    BattleVisual_RunUnitPresentationSequence(self);
    gBattleVisualUnitPresentationTask.f0 = 0;
}
