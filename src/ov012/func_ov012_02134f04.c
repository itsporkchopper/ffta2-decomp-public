#include "types.h"

extern void func_ov012_02134da4(void);
extern void func_020b1cfc(u32, u32, void *, void *);

void func_ov012_02134f04(u32 a, u32 b)
{
    u32 s[3];
    s[1] = a;
    s[2] = b;
    func_020b1cfc(0, 0x88, func_ov012_02134da4, s);
}
