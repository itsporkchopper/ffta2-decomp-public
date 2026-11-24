#include "types.h"

extern void Obj_DestroyById(void *p);

void func_0210ea28(void *a, u16 *b)
{
    Obj_DestroyById(a);
    *b = 0xffff;
}
