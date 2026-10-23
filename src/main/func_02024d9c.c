#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;
extern u32 func_020241e0(u32, u32, u32);

void func_02024d9c(s32 a)
{
    if (data_02128014.w8 != 0) {
        return;
    }
    if (a >= 8) {
        return;
    }
    data_02128014.w8 = func_020241e0(8, a, 1);
}
