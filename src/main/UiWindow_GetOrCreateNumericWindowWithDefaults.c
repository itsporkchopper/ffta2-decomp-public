#include "types.h"
extern void *UiWindow_GetOrCreateNumericWindow(void *a, s32 b);
void *UiWindow_GetOrCreateNumericWindowWithDefaults(void *a)
{
    return UiWindow_GetOrCreateNumericWindow(a, 0);
}
