#include "types.h"
extern void MenuWidget_SetUnitPreviewVisibility(void *a, u32 b);
void MenuWidget_HideUnitPreviewsIfDisabled(void *window, u32 enabled) {
    if (enabled == 0) {
        MenuWidget_SetUnitPreviewVisibility(window, 0);
    }
}
