#include "types.h"

extern u8 data_ov007_02142970[];
extern u8 *func_020cb288(u32 a);

u32 func_ov007_0213647c(u32 a, u32 b)
{
    u8 *p;
    if (b != 0 && data_ov007_02142970[0] != 0) {
        return 0;
    }
    p = func_020cb288(a);
    if (p == 0) {
        return 0;
    }
    return p[0] != 1;
}
