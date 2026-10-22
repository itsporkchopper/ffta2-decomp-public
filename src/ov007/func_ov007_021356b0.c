#include "types.h"

extern u8 *data_ov007_02142960;

u32 func_ov007_021356b0(void)
{
    u32 s;
    if (data_ov007_02142960 == 0) {
        return 1;
    }
    s = data_ov007_02142960[0x7c];
    if (s == 3 || s == 0xe) {
        return 1;
    }
    return 0;
}
