#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *Mem_AllocHeap5Tail(s32 a);
extern void func_020ee3ac(u8 *a, s32 b);

void func_0206ed34(s32 a)
{
    u8 *g;
    if (*(u8 **)(Battle_GetContext() + 0xc000 + 0x924) != 0) return;
    g = Battle_GetContext();
    *(u8 **)(g + 0xc000 + 0x924) = Mem_AllocHeap5Tail(0x6ec);
    func_020ee3ac(*(u8 **)(Battle_GetContext() + 0xc000 + 0x924), a);
}
