#include "types.h"

extern void func_ov012_02135828(void);
extern void func_020b1cfc(u32, u32, void *, void *);

void func_ov012_021359c8(u8 a, u8 b, u32 c, u32 d, u32 e)
{
    struct {
        u8 a;
        u8 b;
        u32 c;
        u32 d;
        u32 e;
        u32 pad;
        void *p;
        u32 pad2;
    } s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    s.e = e;
    s.p = &s;
    func_020b1cfc(0, 0x98, func_ov012_02135828, &s.pad);
}
