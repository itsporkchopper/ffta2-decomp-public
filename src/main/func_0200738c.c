#include "types.h"

typedef struct { u8 pad[0x64]; u32 state; } T;

extern u32 func_02008b2c(void);
extern void func_02006e24(void);
extern void func_02008b40(u32);

void func_0200738c(T *t)
{
    u32 s = func_02008b2c();

    t->state = 1;
    func_02006e24();
    func_02008b40(s);
}
