#include "types.h"

extern u8 *gClanPubWindow;

u32 func_ov007_021356b0(void)
{
    u32 s;
    if (gClanPubWindow == 0) {
        return 1;
    }
    s = gClanPubWindow[0x7c];
    switch (s) {
    case 3:
    case 0xe:
        return 1;
    }
    return 0;
}
