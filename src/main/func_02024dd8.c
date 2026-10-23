#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;
extern s32 func_02027de8(u32);

BOOL func_02024dd8(void)
{
    if (data_02128014.w8 == 0) {
        return 1;
    }
    return func_02027de8(data_02128014.w8) == 2;
}
