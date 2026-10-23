#include "types.h"

extern void *func_020415ec(void *p);

void func_02040658(u8 *a)
{
    *(void **)(a + 0x150) = func_020415ec(*(void **)(a + 0x150));
}
