#include "types.h"
extern void *UiElement_FindById(void *p, u32 id);
extern void func_020e6550(void *p, s32 a, s32 b);
void func_020fd808(u8 *o)
{
    func_020e6550(UiElement_FindById(o + 0x24, 0), 0, 0);
}
