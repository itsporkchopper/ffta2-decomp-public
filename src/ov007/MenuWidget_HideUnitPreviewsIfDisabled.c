#include "types.h"
extern void MenuWidget_SetUnitPreviewVisibility(void *window, u32 visible);
void MenuWidget_HideUnitPreviewsIfDisabled(void *window, u32 enabled) {
    if (enabled == 0) {
        MenuWidget_SetUnitPreviewVisibility(window, 0);
    }
}
