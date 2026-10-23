#include "types.h"
extern s32 func_020085bc(void);
extern u64 func_02008634(void);
extern struct { u32 a; u32 b; u64 c; } data_02132e84;
void func_02113e64(void)
{
    if (func_020085bc() == 0) return;
    data_02132e84.b = 1;
    data_02132e84.c = func_02008634();
    data_02132e84.a = 1;
}
