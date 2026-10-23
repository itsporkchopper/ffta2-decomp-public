#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_020427b8(s32 a);
extern void func_020ee3ac(u8 *a, s32 b);

void func_0206ed34(s32 a)
{
    u8 *g;
    if (*(u8 **)(func_020672ec() + 0xc000 + 0x924) != 0) return;
    g = func_020672ec();
    *(u8 **)(g + 0xc000 + 0x924) = func_020427b8(0x6ec);
    func_020ee3ac(*(u8 **)(func_020672ec() + 0xc000 + 0x924), a);
}
