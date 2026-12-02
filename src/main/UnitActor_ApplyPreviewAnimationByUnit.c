#include "types.h"
extern void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32 unit, s32 b, s32 previewAnimationEnabled, s32 d);

void UnitActor_ApplyPreviewAnimationByUnit(s32 unit, s32 previewVariant, s32 c)
{
    UnitActor_ConfigureWorkingEntryAnimationByUnit(unit, previewVariant, 1, c);
}
