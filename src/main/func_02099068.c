#include "types.h"

extern s32 UiWindow_GetDefaultNumericWindowState(void);

BOOL func_02099068(void)
{
    return UiWindow_GetDefaultNumericWindowState() == 4;
}
