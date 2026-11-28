#include "types.h"

extern s32 gUiWindowSharedTextChoiceAndSequenceStorage[];

void UiWindow_SetSharedTextAllocation(s32 sharedTextAllocation)
{
    gUiWindowSharedTextChoiceAndSequenceStorage[0] = sharedTextAllocation;
}
