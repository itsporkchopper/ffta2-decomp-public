#include "menu_widget_grid.h"

extern BOOL UiWindow_IsRequestComplete(u8 *requestAddress);
extern void UiWindow_DestroyRequest(void *request);

void MenuWidget_DestroyCompletedGridEntryMessageRequest(MenuWidgetEntryGrid *grid)
{
    if (grid->entryMessageRequest == 0) {
        return;
    }
    if (UiWindow_IsRequestComplete(grid->entryMessageRequest) == 0) {
        return;
    }
    UiWindow_DestroyRequest(grid->entryMessageRequest);
    grid->entryMessageRequest = 0;
}
