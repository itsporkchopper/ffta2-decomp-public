#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dd2c[];
typedef struct { u8 pad[0x2e]; u8 b2e; } T;
s32 func_020d8e98(void *s)
{
    T *t;
    s32 a;
    func_01ff9218(s, data_0211dd2c, &t, &a);
    t->b2e = a;
    return 2;
}
