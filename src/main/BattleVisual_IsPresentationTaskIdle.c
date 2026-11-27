#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G gBattleVisualUnitPresentationTask;
BOOL BattleVisual_IsPresentationTaskIdle(void)
{
    return gBattleVisualUnitPresentationTask.f0 == 0;
}
