#include "types.h"

extern struct { u32 pad[8]; u32 f20; } data_02132410;

void func_0210a3b0(u32 a)
{
    data_02132410.f20 = a;
}
