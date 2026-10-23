#include "types.h"
extern u8 data_02132f3c[];
extern u8 data_02132eb4[];
extern s32 func_020865d0(void *, u32, void *, s32);
s32 func_021144c8(u32 a, u32 b)
{
    if (a == 4) {
        return func_020865d0(data_02132f3c + a * 0x14, b, data_02132eb4, 3);
    } else {
        return func_020865d0(data_02132f3c + a * 0x14, b, data_02132eb4, 4);
    }
}
