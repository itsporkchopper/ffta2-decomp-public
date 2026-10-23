#include "types.h"

extern void *func_020415a0(void *p);

void func_02040640(u8 *a)
{
    *(void **)(a + 0x150) = func_020415a0(*(void **)(a + 0x150));
}
