#include "types.h"

extern s32 func_02089448(void);
extern void func_02113300();
extern u8 *func_0201db30(s32, void *, s32, s32);
extern void func_02089438(void);

void func_02113348(void)
{
    u8 *o;
    if (func_02089448() != 0) return;
    o = func_0201db30(5, func_02113300, 0, 0xb0);
    *(s32 *)(o + 8) = 0;
    func_02089438();
}
