#include "types.h"

extern u8 *data_ov007_02142960;

u8 func_ov007_02135488(void)
{
    u32 f;
    if (data_ov007_02142960 == 0) {
        return 1;
    }
    f = *(u32 *)(data_ov007_02142960 + 0xa8);
    if (((s32)(f << 29)) >> 31 == 0) {
        return 0;
    }
    return (((s32)(f << 30)) >> 31) ? 2 : 1;
}
