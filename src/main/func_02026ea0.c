#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
} data_02128300;

void func_02026ea0(u32 v)
{
    data_02128300.w4 = v;
}
