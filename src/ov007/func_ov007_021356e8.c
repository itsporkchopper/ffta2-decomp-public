#include "types.h"

extern u8 *data_ov007_02142960;

u32 func_ov007_021356e8(void)
{
    if (data_ov007_02142960 == 0) {
        return 0;
    }
    return data_ov007_02142960[0x7c] == 3;
}
