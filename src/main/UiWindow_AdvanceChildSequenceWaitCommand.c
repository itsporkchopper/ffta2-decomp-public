#include "types.h"

extern struct { u8 *entryTitleSequenceWindow; u8 *childRequestSequenceWindow; } gUiWindows;
extern u32 UiSequence_GetCurrentCommandType(u8 *sequenceObject);
extern BOOL UiSequence_AdvanceCommand(u8 *sequenceObject);

void UiWindow_AdvanceChildSequenceWaitCommand(void)
{
    if (gUiWindows.childRequestSequenceWindow == 0) return;
    if (UiSequence_GetCurrentCommandType(gUiWindows.childRequestSequenceWindow) != 4) return;
    UiSequence_AdvanceCommand(gUiWindows.childRequestSequenceWindow);
}
