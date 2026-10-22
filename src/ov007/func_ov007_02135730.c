#include "types.h"

extern u8 *data_ov007_02142960;

u32 func_ov007_02135730(void)
{
    u8 *p = data_ov007_02142960;
    if (p == 0) {
        return 6;
    }
    return p[p[0x83] * 0x7c + 0xcf];
}
