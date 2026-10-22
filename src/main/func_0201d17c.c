#include "types.h"

typedef struct { u32 w0; u8 pad4[2]; u8 b6; u8 b7; } T;

extern u32 func_0201b7a0(u32 a, u32 b, u32 c);
extern u32 func_0201b8e0(u32 a, u32 b);
extern u32 func_0201c768(u32 a, u32 b, u32 c, u32 d, u32 *e);
extern void func_0201b838(u32 a);
extern void func_0201b844(u32 a, u8 *b, u32 c, u32 d);
extern void func_0201b504(u32 a, u32 b);
extern void func_0201b518(u32 a, u32 b);
extern void func_0201b55c(u32 a, u32 b, u32 c);

u32 func_0201d17c(u32 a, u32 b, u32 c, u32 d, T *e, u8 *q, u32 f, u32 g)
{
    u32 r5;
    u32 l4;
    r5 = func_0201b7a0(a, b, d);
    if (r5 == 0) {
        return 0;
    }
    if (func_0201c768(c, 6, func_0201b8e0(b, r5), 0, &l4) != 0) {
        func_0201b838(r5);
        return 0;
    }
    func_0201b844(r5, q + *(u32 *)(q + 0x18), e->w0, l4);
    func_0201b504(a, e->b6);
    func_0201b518(a, e->b7);
    func_0201b55c(a, f, g);
    return 1;
}
