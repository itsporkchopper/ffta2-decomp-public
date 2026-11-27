#include "types.h"

extern s32 Scene_GetMenuTaskHandle(void);

BOOL func_02113380(void)
{
    return Scene_GetMenuTaskHandle() == 0;
}
