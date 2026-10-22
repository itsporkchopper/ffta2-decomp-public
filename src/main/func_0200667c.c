#include "types.h"

typedef struct { void (*fn)(u32); u32 flag; u32 arg; } Ent;
extern Ent data_0211e93c[];
extern u32 func_02006738(u32);

void func_0200667c(u32 i, void (*fn)(u32), u32 arg)
{
    u32 b = i + 8;
    data_0211e93c[i].fn = fn;
    data_0211e93c[i].arg = arg;
    data_0211e93c[i].flag = func_02006738(1 << b) & (1 << b);
}
