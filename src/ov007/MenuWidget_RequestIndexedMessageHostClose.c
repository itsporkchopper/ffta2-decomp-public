#include "menu_widget_kinds.h"

extern void UiSequence_RequestAdvance(u32 requestAddress);

void MenuWidget_RequestIndexedMessageHostClose(MenuWidgetIndexedMessageHost *host)
{
    if (host == 0) {
        return;
    }
    if (host->widget.lifecycleFlags.closing) {
        return;
    }
    if (host->widget.lifecycleFlags.closed) {
        return;
    }
    if (host->widget.kind == 0) {
        host->resultCode = 0;
        if (host->indexRequest != 0) {
            UiSequence_RequestAdvance(host->indexRequest);
        }
        if (host->messageRequest != 0) {
            UiSequence_RequestAdvance(host->messageRequest);
        }
    }
    host->widget.lifecycleFlags.ready = 0;
    host->widget.lifecycleFlags.closeRequested = 1;
    host->widget.lifecycleFlags.closing = 1;
}
