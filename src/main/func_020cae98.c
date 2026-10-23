#include "types.h"
typedef struct { u32 v; u32 pad; } P;
extern P data_02131458[];
extern void func_0201f188(u32 p);
void func_020cae98(u32 idx)
{
    u32 n = idx;
    if (n > 0x2d) n = 0x2d;
    if (data_02131458[n].v == 0) return;
    func_0201f188(data_02131458[n].v);
    data_02131458[n].v = 0;
}
