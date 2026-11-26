#include "types.h"

extern s32 WM_GetLinkLevel(void);

s32 WH_GetLinkLevel(void)
{
    return WM_GetLinkLevel();
}
