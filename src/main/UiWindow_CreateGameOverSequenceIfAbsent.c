#include "types.h"

extern s32 gUiWindows[];
extern void UiWindow_HandleGameOverSequenceMessage(void);
extern void UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);

void UiWindow_CreateGameOverSequenceIfAbsent(void)
{
    if (gUiWindows[11] != 0) return;
    UiObj_Create(0, 0x1b0, UiWindow_HandleGameOverSequenceMessage, 0);
}
