#include "menu_widget_kinds.h"
void MenuWidget_SetInteractionEnabled(MenuWidgetObject *widget, u32 enabled)
{
    u32 interactionSuppressed;
    if (widget == 0) return;
    switch (enabled) {
    default:
        interactionSuppressed = 0;
        break;
    case 0:
        interactionSuppressed = 1;
        break;
    }
    ((MenuWidgetInteractiveLifecycleFlags *)&widget->lifecycleWord)->interactionSuppressed = interactionSuppressed;
}
