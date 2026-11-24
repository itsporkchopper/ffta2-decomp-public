#include "types.h"

extern void *UiElement_FindById(void *p, s32 n);
extern void func_020b039c(void *p);

void func_020de61c(u8 *o)
{
    if (o == 0) return;
    func_020b039c(UiElement_FindById(o + 0x24, 2));
}
