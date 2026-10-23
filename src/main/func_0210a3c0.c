#include "types.h"

extern struct { u32 pad[8]; u32 f20; } data_02132410;

u32 func_0210a3c0(void)
{
    return data_02132410.f20;
}
