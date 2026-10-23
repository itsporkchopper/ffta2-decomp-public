#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u8 *f18; u8 b1c; } data_02132410;
extern s32 func_020ca3f8(u8 *a, u8 *b);
extern s32 func_020ca7b4(void *p, u32 a, u32 b, s32 c);
s32 func_02108e2c(void)
{
    u8 b[2];
    if (func_020ca3f8(&b[1], &b[0]) == 0) {
        return -1;
    }
    return func_020ca7b4(data_02132410.f18 + 0x7c, b[1], b[0], 8);
}
