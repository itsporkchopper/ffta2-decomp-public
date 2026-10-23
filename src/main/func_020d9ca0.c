#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de18[];
typedef struct T { u8 pad[0x116]; u16 h116; } T;
s32 func_020d9ca0(u8 *s)
{
    T *t = *(T **)(s + 0x2d0);
    s32 a;
    func_01ff9218(s, data_0211de18, &a);
    t->h116 = a;
    t->h116 |= 0x1000;
    return 2;
}
