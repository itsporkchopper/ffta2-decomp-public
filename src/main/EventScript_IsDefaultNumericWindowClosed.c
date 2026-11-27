#include "types.h"

extern s32 UiWindow_GetDefaultNumericWindowState(void);

BOOL EventScript_IsDefaultNumericWindowClosed(void)
{
    return UiWindow_GetDefaultNumericWindowState() == 6;
}
