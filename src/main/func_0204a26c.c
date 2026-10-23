#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298dc[];
extern E data_021298e8[];
extern void func_0201ffe8(u32 a);
extern void func_02049d74(E *e);
void func_0204a26c(u32 i)
{
    if (data_021298e8[i].a != 0) func_0201ffe8(data_021298e8[i].a);
    func_02049d74(&data_021298dc[i]);
}
