#include "types.h"

extern u8 *gClanPubWindow;

u32 func_ov007_021356e8(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return gClanPubWindow[0x7c] == 3;
}
