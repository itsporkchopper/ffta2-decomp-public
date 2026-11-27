#include "types.h"

extern s32 Scene_GetMenuTaskHandle(void);

BOOL CharaMake_IsMenuTaskAbsent(void)
{
    return Scene_GetMenuTaskHandle() == 0;
}
