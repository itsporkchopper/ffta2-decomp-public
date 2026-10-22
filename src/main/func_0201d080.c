#include "types.h"

typedef struct { u8 pad0[6]; u8 b6; u8 b7; } T;

extern u32 func_0201b7a0(u32 a, u32 b, u32 c);
extern u32 func_0201b8e0(u32 a, u32 b);
extern u32 func_0201c768(u32 a, u32 b, u32 c, u32 d, u32 *e);
extern u32 func_0201c6e4(u32 a, u32 b, u32 c, u32 d, u8 **e);
extern void func_0201b838(u32 a);
extern void func_0201b844(u32 a, u8 *b, u32 c, u32 d);
extern void func_0201b504(u32 a, u32 b);
extern void func_0201b518(u32 a, u32 b);
extern void func_0201b538(u32 a, u32 b);

u32 func_0201d080(u32 a, u32 b, u32 c, u32 d, T *e, u32 f)
{
    u32 r4;
    u32 r7;
    u8 *l8;
    u32 l4;
    r4 = func_0201b7a0(a, b, d);
    if (r4 == 0) {
        return 0;
    }
    r7 = func_0201b8e0(b, r4);
    if (func_0201c768(c, 6, r7, 0, &l4) != 0) {
        func_0201b838(r4);
        return 0;
    }
    if (func_0201c6e4(f, 1, r7, 0, &l8) != 0) {
        func_0201b838(r4);
        return 0;
    }
    func_0201b844(r4, l8 + *(u32 *)(l8 + 0x18), 0, l4);
    func_0201b504(a, e->b6);
    func_0201b518(a, e->b7);
    func_0201b538(a, f);
    return 1;
}
