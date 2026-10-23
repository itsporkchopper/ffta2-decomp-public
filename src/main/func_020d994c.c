#include "types.h"
extern void func_0201f188(void *);
typedef struct T { u8 pad[0x124]; void *f124; } T;
s32 func_020d994c(u8 *s)
{
    T *t = *(T **)(s + 0x2d0);
    if (t->f124 != 0) {
        func_0201f188(t->f124);
        t->f124 = 0;
    }
    return 2;
}
