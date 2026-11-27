#include "types.h"

extern s32 UiWindow_GetDefaultNumericWindowState(void);

BOOL func_02099080(void)
{
    return UiWindow_GetDefaultNumericWindowState() == 6;
}
