#include "types.h"
extern u32 func_02066934(u32 a);
extern u32 func_02066964(u32 a, u32 b);
extern void func_0203a800(u32 a);
extern void func_0201f188(void);
u32 func_02066990(u32 a, u32 b)
{
    u32 h = func_02066934(b);
    u32 r = func_02066964(h, a);
    func_0203a800(h);
    func_0201f188();
    return r;
}
