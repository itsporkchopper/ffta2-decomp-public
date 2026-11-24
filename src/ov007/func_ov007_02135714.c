#include "types.h"

extern u8 *gClanPubWindow;

u32 func_ov007_02135714(void)
{
    if (gClanPubWindow != 0) {
        return gClanPubWindow[0x83];
    }
    return 0;
}
