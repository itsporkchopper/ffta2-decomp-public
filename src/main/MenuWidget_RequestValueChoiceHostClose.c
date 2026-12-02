#include "menu_widget_grid.h"

typedef struct {
    MenuWidgetObject widget;
    u8 pad84[8];
    s32 choiceRequest;
} MenuWidgetValueChoiceHostView;

extern void UiSequence_RequestAdvance(s32);

void MenuWidget_RequestValueChoiceHostClose(MenuWidgetValueChoiceHostView *host)
{
    if (host == 0) return;
    if (host->widget.lifecycleFlags.closing) return;
    if (host->widget.lifecycleFlags.closed) return;
    if (host->widget.kind == 1) {
        UiSequence_RequestAdvance(host->choiceRequest);
    }
    host->widget.lifecycleFlags.ready = 0;
    host->widget.lifecycleFlags.closeRequested = 1;
    host->widget.lifecycleFlags.closing = 1;
}
