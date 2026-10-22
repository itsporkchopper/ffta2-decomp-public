#include "types.h"

extern u32 data_02120958;
extern void func_0200c6d8(u32);

void func_0200c120(u32 a)
{
    if (data_02120958 == 0) {
        data_02120958 = 1;
        func_0200c6d8(a);
    }
}
