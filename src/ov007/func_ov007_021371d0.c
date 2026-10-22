#include "types.h"

extern void func_02009650(void *a, void *b, u32 n);
extern void func_ov007_02136fd0(void *p, void *q, u32 r);
extern void func_ov007_021370c0(void *p, u32 i);

void func_ov007_021371d0(u8 *p, u8 *q, u32 r)
{
    if (q[0] >= 10) return;
    func_02009650(q, p + 0x88, 0xc);
    func_ov007_02136fd0(p, q, r);
    func_ov007_021370c0(p, q[0]);
}
