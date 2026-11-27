#include "types.h"

extern s32 gUiWindowSharedTextChoiceAndSequenceStorage[];
extern s32 UiWindow_IsFiveChoiceWindowAbsent(void);

s32 UiWindow_GetFiveChoiceIndexIfAbsent(void)
{
    if (UiWindow_IsFiveChoiceWindowAbsent() != 0) return gUiWindowSharedTextChoiceAndSequenceStorage[1];
    return -1;
}
