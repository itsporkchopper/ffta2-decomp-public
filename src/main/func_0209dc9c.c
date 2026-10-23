#include "types.h"
typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 a : 2;
    u32 f18 : 1;
    u32 pad1 : 1;
    u32 f20 : 1;
} W;
extern void func_02090914(u32 a, u32 b);
extern void func_020906c4(u32 a, s32 b, s32 c);
extern W *func_020bce48(u32 a);
extern s32 func_02090950(u32 a);
extern s32 func_020907c0(u32 a);
s32 func_0209dc9c(u8 *self, u8 *p) {
    u32 id = p[2];
    s32 b = (s8)p[3];
    s32 c = (s8)p[4];
    W *w;
    func_02090914(id, p[5] != 0);
    func_020906c4(id, b, c);
    w = func_020bce48(id);
    w->f18 = (p[5] != 0);
    w->lo = b;
    w->mid = c;
    w->a = 1;
    w->f20 = 1;
    if (func_02090950(id) != 0 || func_020907c0(id) != 0) return 0x10;
    self[0xc] = id;
    return 0x1b;
}
