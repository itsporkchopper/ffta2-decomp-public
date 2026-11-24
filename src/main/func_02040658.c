#include "types.h"

extern void *List_Remove(void *p);

void func_02040658(u8 *a)
{
    *(void **)(a + 0x150) = List_Remove(*(void **)(a + 0x150));
}
