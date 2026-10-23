#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211ddac[];
typedef struct { u8 pad[0x28]; u8 b28; } T;
s32 func_020d95dc(void *s)
{
    s32 a;
    T *t;
    func_01ff9218(s, data_0211ddac, &t, &a);
    t->b28 = a;
    return 2;
}
