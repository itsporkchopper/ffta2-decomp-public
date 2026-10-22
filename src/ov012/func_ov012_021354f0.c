#include "types.h"

extern void func_ov012_02135420(u8 *);

void func_ov012_021354f0(u8 *o, u32 i)
{
    if (i >= 2) return;
    if (i == o[0x85]) return;
    o[0x85] = i;
    func_ov012_02135420(o);
}
