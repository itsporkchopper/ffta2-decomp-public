#include "types.h"
typedef struct { u32 v; u32 pad; } P;
extern P data_02131458[];
extern P data_0213145c[];
u32 func_020caed0(u32 idx)
{
    u32 n = idx;
    if (n > 0x2d) n = 0x2d;
    if (data_0213145c[n].v != 0) return 0;
    return data_02131458[n].v;
}
