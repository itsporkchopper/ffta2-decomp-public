#include "types.h"
extern u32 *func_02009ffc(u32);
extern void func_0200a084(u32 *);
void PushCommand_impl(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u32 *p = func_02009ffc(1);
    if (p == 0) return;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    p[5] = e;
    func_0200a084(p);
}
