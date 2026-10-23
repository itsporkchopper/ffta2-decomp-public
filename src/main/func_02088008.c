#include "types.h"

extern struct { u8 pad[0x2d0]; u32 b0 : 1; } data_0212eb3c;

void func_02088008(void)
{
    data_0212eb3c.b0 = 0;
}
