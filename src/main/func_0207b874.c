#include "types.h"

extern void *func_020427b8(u32);
extern void func_02009594(void *, u32, u32);

void *func_0207b874(void)
{
    void *p = func_020427b8(0x20);
    func_02009594(p, 0, 0x20);
    return p;
}
