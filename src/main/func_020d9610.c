#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211ddb4[];
typedef struct { u8 pad[0x2c]; u32 f2c; } T;
s32 func_020d9610(void *s)
{
    s32 a;
    T *t;
    func_01ff9218(s, data_0211ddb4, &t, &a);
    t->f2c = (u16)a;
    return 2;
}
