#include "types.h"

extern u32 func_02008b2c(void);
extern void func_02006e24(void);
extern void func_02008b40(u32);

void func_020073dc(void)
{
    u32 s = func_02008b2c();

    func_02006e24();
    func_02008b40(s);
}
