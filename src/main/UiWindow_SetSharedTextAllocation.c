#include "types.h"

extern s32 gUiWindowSharedTextChoiceAndSequenceStorage[];

void UiWindow_SetSharedTextAllocation(s32 v)
{
    gUiWindowSharedTextChoiceAndSequenceStorage[0] = v;
}
