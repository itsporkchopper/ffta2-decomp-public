#include "types.h"

extern u32 func_ov007_0213602c(u8 *a, u8 *out);

u32 func_ov007_0213608c(u8 *a, u8 *out)
{
    if (a == 0) {
        return 0;
    }
    if (a[0x7c] != 0x12) {
        return 0;
    }
    return func_ov007_0213602c(a, out);
}
