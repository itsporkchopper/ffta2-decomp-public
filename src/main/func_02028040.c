#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 pad[0x48]; } E;
extern E data_02128a3c[4];
extern void func_0202802c(E *e);

void func_02028040(void)
{
    s32 i = 0;
    goto test;
body:
    func_0202802c(&data_02128a3c[i]);
    i++;
test:
    if (i < 4) goto body;
}
