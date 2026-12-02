#include "types.h"
extern void *UiWindow_GetOrCreateNumericWindow(void *a, s32 configuration);
void *UiWindow_GetOrCreateNumericWindowWithDefaults(void *displayType)
{
    return UiWindow_GetOrCreateNumericWindow(displayType, 0);
}
