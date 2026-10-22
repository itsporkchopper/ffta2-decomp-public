#include "types.h"

extern u8 *data_ov007_02142960;

u32 func_ov007_02135714(void)
{
    if (data_ov007_02142960 != 0) {
        return data_ov007_02142960[0x83];
    }
    return 0;
}
