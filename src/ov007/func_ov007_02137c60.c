#include "types.h"

extern u8 data_ov007_021428e9[];

u32 func_ov007_02137c60(u32 i)
{
    if (i >= 6) {
        return 0;
    }
    return data_ov007_021428e9[i * 10];
}
