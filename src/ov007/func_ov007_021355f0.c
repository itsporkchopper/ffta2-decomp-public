#include "types.h"

extern u8 *data_ov007_02142960;
extern u32 func_ov007_02133fdc(u8 *p);

u32 func_ov007_021355f0(void)
{
    if (data_ov007_02142960 == 0) {
        return 0;
    }
    return func_ov007_02133fdc(data_ov007_02142960);
}
