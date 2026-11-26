#include "types.h"
extern void MenuWidget_SetUnitPreviewVisibility(void *a, u32 b);
void MenuWidget_HideUnitPreviewsIfDisabled(void *a, u32 b) {
    if (b == 0) {
        MenuWidget_SetUnitPreviewVisibility(a, 0);
    }
}
