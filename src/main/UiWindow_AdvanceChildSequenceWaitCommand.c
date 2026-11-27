#include "types.h"

typedef struct { s32 f0; void *f4; } G;
extern G gUiWindows;
extern s32 UiSequence_GetCurrentCommandType(void);
extern void UiSequence_AdvanceCommand(void *);

void UiWindow_AdvanceChildSequenceWaitCommand(void)
{
    if (gUiWindows.f4 == 0) return;
    if (UiSequence_GetCurrentCommandType() != 4) return;
    UiSequence_AdvanceCommand(gUiWindows.f4);
}
