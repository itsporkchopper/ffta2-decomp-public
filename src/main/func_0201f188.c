#include "types.h"

extern u32 func_0201a9b4(void);
extern void func_0201af2c(u32 a, u32 b);

void func_0201f188(u32 x)
{
    if (x == 0) {
        return;
    }
    func_0201af2c(func_0201a9b4(), x);
}
