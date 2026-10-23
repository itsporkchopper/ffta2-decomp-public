#include "types.h"
extern struct { u8 pad[4]; s8 f4; } data_0211c9a8;
extern void func_02084738(s32);
void func_020847fc(void)
{
    func_02084738(0);
    data_0211c9a8.f4 = -1;
}
