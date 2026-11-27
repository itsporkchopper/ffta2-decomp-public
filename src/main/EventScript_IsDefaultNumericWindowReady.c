#include "types.h"

extern s32 UiWindow_GetDefaultNumericWindowState(void);

BOOL EventScript_IsDefaultNumericWindowReady(void)
{
    return UiWindow_GetDefaultNumericWindowState() == 4;
}
