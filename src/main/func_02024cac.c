#include "types.h"

extern u32 Efx_RequestMagicResource(u32, u32);
extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;

void func_02024cac(void)
{
    data_02128014.w0 = Efx_RequestMagicResource(0x84, 1);
}
