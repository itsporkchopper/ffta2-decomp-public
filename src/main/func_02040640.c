#include "types.h"

extern void *List_Append(void *p);

void func_02040640(u8 *a)
{
    *(void **)(a + 0x150) = List_Append(*(void **)(a + 0x150));
}
