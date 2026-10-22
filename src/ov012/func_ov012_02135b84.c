#include "types.h"

extern void func_020850f8(u32, s32 *, s32 *);
extern void func_ov012_02135b14(u8 *, s32);

void func_ov012_02135b84(u8 *o, u32 id)
{
    s32 a, b;
    func_020850f8(id, &a, &b);
    func_ov012_02135b14(o, a);
}
