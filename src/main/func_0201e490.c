#include "types.h"

extern void func_0210ce94(u32 a);
extern u32 func_020108bc(void);
extern u32 func_02010874(void);

void func_0201e490(void)
{
    u32 a, b;
    func_0210ce94(0);
    a = func_020108bc();
    if (a == 0) return;
    b = func_02010874();
    if (b == 0) return;
    if (a == 0x3130 && b == 0x45584641) {
        func_0210ce94(1);
    }
}
