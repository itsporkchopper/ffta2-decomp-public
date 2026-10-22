#include "types.h"

extern u8 data_ov007_021428ea[];
extern u32 func_ov007_02137c60(u32 i);

u32 func_ov007_02137c84(u32 a, u32 b)
{
    if (b >= func_ov007_02137c60(a)) {
        return 0;
    }
    return *(u8 *)(b + (u32)(data_ov007_021428ea + a * 10));
}
