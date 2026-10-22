#include "types.h"

extern u32 func_0200e4e0(void *, u32 *);
extern void func_0200e084(u32, u32 *);
extern void func_0200e044(void);

u32 func_0200e58c(void)
{
    u32 r;
    u32 s = func_0200e4e0(func_0200e084, &r);
    if (s != 0) {
        return s;
    }
    func_0200e044();
    return r;
}
