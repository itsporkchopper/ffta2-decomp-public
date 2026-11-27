#include "types.h"
extern void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32 a, s32 b, s32 c, s32 d);

void UnitActor_ApplyPreviewAnimationByUnit(s32 a, s32 b, s32 c)
{
    UnitActor_ConfigureWorkingEntryAnimationByUnit(a, b, 1, c);
}
