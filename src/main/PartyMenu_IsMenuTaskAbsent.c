#include "types.h"

extern s32 Scene_GetMenuTaskHandle(void);

s32 PartyMenu_IsMenuTaskAbsent(void)
{
    return Scene_GetMenuTaskHandle() == 0;
}
