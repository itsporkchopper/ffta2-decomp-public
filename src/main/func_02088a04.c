#include "types.h"

extern s32 MenuGraphics_PrepareSharedSubDisplayResources(void);

s32 func_02088a04(void)
{
    return MenuGraphics_PrepareSharedSubDisplayResources() != 0;
}
