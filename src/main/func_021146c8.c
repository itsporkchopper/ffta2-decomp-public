#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; } data_02132ea8;
u32 func_021146c8(u32 a)
{
    if (a > data_02132ea8.f8) return 0;
    return data_02132ea8.f4;
}
