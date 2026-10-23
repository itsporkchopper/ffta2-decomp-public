#include "types.h"

extern struct { u32 f0; u32 pad; u32 f8; } data_02132bc4;

u32 func_021121e0(void)
{
    return data_02132bc4.f8;
}
