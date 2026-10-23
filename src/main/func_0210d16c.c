#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} O;

extern void func_02113ddc(s32 a);
extern void func_0200f610(u32 a);
extern void func_0200f620(u32 a);
extern void func_0200faf0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern s32 func_0200fd58(void);
extern void func_0201e21c(s32 a);
extern s32 func_0200f5c4(void);

s32 func_0210d16c(O *o, u16 *h, void *a, s32 b, s32 c)
{
    s32 r;
    func_02113ddc(0);
    func_0200f610(*h);
    func_0200faf0(a, c, b, 0, 0, 1, 8, 0xa, 2);
    for (;;) {
        if (func_0200fd58() == 1) break;
        if (o == 0) func_0201e21c(1);
        else o->cb(1);
    }
    if (func_0200f5c4() != 0) r = 1; else r = 0;
    func_0200f620(*h);
    func_02113ddc(1);
    return r;
}
