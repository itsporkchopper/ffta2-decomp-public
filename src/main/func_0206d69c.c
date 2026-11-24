#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_020fbcb8(void *, s32);
void func_0206d69c(s32 a)
{
    func_020fbcb8(Battle_GetContext() + 0x328 + 0xc400, a);
}
