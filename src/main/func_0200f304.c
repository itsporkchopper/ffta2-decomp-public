#include "types.h"
typedef struct { u32 *f0; u8 pad4[4]; s32 f8; s32 fc; u32 f10[2]; s32 f18; } G;
extern G data_02120b20;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02008e98(void);
extern void func_020072d4(u32 *);
void func_0200f304(s32 a, s32 b) {
    G *g = (G *)(u32)&data_02120b20;
    u32 s = func_02008b2c();
    if (g->f8 == a) {
        if (g->f18 != b) {
            func_02008e98();
        }
    } else {
        goto cond;
    body:
        func_020072d4(g->f10);
    cond:
        if (g->f8 != -3) goto body;
        g->f8 = a;
        g->f18 = b;
    }
    g->fc++;
    *g->f0 = 0;
    func_02008b40(s);
}
