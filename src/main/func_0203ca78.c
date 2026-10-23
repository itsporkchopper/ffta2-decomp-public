#include "types.h"
extern void func_0203c95c(void *p, u32 a, u32 b, u32 c);
extern void func_0203c134(void *x);
extern void func_0203c9ac(void *p, void *buf);
extern void func_0203ca24(void *p, void *buf, void *x);
void func_0203ca78(void *p, void *x, u32 a, u32 b, u32 c)
{
    u32 buf[2];
    func_0203c95c(p, a, b, c);
    func_0203c134(x);
    func_0203c9ac(p, buf);
    func_0203ca24(p, buf, x);
}
