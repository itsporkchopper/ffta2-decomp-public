#include "types.h"

extern u32 func_0200e32c(u32, u32, void *, u32 *);
extern void func_0200e084(u32, u32 *);
extern void func_0200e044(void);

u32 func_0200e398(u32 a, u32 b)
{
    u32 r;
    u32 s = func_0200e32c(a, b, func_0200e084, &r);
    if (s != 0) {
        return s;
    }
    func_0200e044();
    return r;
}
