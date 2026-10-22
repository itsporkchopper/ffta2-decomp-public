#include "types.h"

extern u8 *data_ov007_02142960;
extern u32 data_ov007_021428d8;
extern u32 func_020e51f0(u32 a, void *b);

u32 func_ov007_02135614(void)
{
    if (data_ov007_02142960 == 0) {
        return 0;
    }
    return func_020e51f0(*(u32 *)(data_ov007_02142960 + 0x2d4), &data_ov007_021428d8);
}
