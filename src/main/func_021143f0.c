#include "types.h"
extern u8 data_02132f3c[];
extern u8 data_02132eb4[];
extern s32 func_020864ac(void *, u32, void *, s32);
s32 func_021143f0(u32 a, u32 sz)
{
    s32 r;
    if (sz == 0) return 0;
    if (sz & 3) sz += 4 - (sz & 3);
    if (a == 4) {
        r = func_020864ac(data_02132f3c + a * 0x14, sz, data_02132eb4, 3);
    } else {
        r = func_020864ac(data_02132f3c + a * 0x14, sz, data_02132eb4, 4);
    }
    if (r == -1) r = 0;
    return r;
}
