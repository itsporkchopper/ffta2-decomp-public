#include "types.h"

typedef struct W W;
struct W {
    u8 tag;
    u32 a;
    u32 pad;
    W *self;
    u32 v;
};

extern void func_020b1cfc(s32 a, s32 b, void *fn, void *p);
extern void func_0210c2d0(void);

void func_0210ce04(u32 a, u32 v)
{
    W w;
    w.v = v;
    w.a = a;
    w.tag = 2;
    w.self = &w;
    func_020b1cfc(0, 0x454, func_0210c2d0, &w.pad);
}
