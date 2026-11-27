#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
extern void BattleVisual_RunUnitPresentationSequence(void *);
void BattleVisual_RunUnitPresentationTask(void *self)
{
    BattleVisual_RunUnitPresentationSequence(self);
    data_02131b50.f0 = 0;
}
