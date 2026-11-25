#include "types.h"

extern u16 gWirelessDriverState;

s32 func_ov013_021361cc(void)
{
    if (gWirelessDriverState != 0) return 0;
    return 3;
}
