#include "types.h"

extern void func_0205384c(u32 a);
extern void func_02084e74(u32 a, void *b);
extern void func_02053788(u32 a, void *b);

void func_ov008_02133034(u32 *p, u32 a)
{
    u32 buf[4];
    func_0205384c(*p);
    func_02084e74(a, buf);
    func_02053788(*p, buf);
}
