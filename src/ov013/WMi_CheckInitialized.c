#include "types.h"

extern u16 gWirelessDriverState;

s32 WMi_CheckInitialized(void)
{
    if (gWirelessDriverState != 0) return 0;
    return 3;
}
