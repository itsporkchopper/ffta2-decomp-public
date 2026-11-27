#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;
extern void func_020d6cac(u32);

void EfxPool_RequestSharedEfxFadeOut(void)
{
    if (data_02128014.w8 == 0) {
        return;
    }
    data_02128014.wc = 1;
    func_020d6cac(1);
}
