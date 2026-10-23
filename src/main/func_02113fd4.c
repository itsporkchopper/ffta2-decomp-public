#include "types.h"
extern struct { u32 base; u32 rem; } data_02132ea0;
u32 func_02113fd4(u32 n)
{
    if (n > data_02132ea0.rem) return 0;
    data_02132ea0.rem -= n;
    return data_02132ea0.base + data_02132ea0.rem;
}
