#include "types.h"

extern void func_ov012_02134924(void);
extern void func_020b1cfc(u32, u32, void *, void *);

void func_ov012_02134cc0(u8 a, u8 b, u8 c, u32 d, u32 e, u32 f, u32 g)
{
    struct {
        u8 a;
        u8 b;
        u8 c;
        u32 d;
        u32 e;
        u32 f;
        u32 g;
        u32 pad;
        void *p;
        u32 pad2;
    } s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    s.e = e;
    s.f = f;
    s.g = g;
    s.p = &s;
    func_020b1cfc(0, 0xb4, func_ov012_02134924, &s.pad);
}
