#include "name_entry.h"

extern BOOL UiWindow_IsRequestComplete(u8 *requestAddress);
extern void UiWindow_DestroyRequest(void *);
extern void NameEntry_RequestWindowDestruction(NameEntryWindow *);
extern void NameEntry_SetInputBlocked(NameEntryWindow *, u32);

void NameEntry_PollPendingWindow(NameEntryWindow *window)
{
    if (window->lifecycleState != NAME_ENTRY_STATE_COMMIT_MESSAGE) return;
    if (window->pendingMessageRequest == 0) return;
    if (UiWindow_IsRequestComplete(window->pendingMessageRequest) == 0) return;
    UiWindow_DestroyRequest(window->pendingMessageRequest);
    window->pendingMessageRequest = 0;
    if (window->pendingMessageResult == 0) {
        NameEntry_RequestWindowDestruction(window);
        window->lifecycleState = NAME_ENTRY_STATE_CLOSING;
    } else {
        NameEntry_SetInputBlocked(window, 0);
        window->lifecycleState = NAME_ENTRY_STATE_INPUT;
    }
}
