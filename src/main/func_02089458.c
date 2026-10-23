#include "types.h"

extern u8 *func_020bcb88(void);

void func_02089458(u16 v)
{
    *(u16 *)(func_020bcb88() + 0xa) = v;
}
