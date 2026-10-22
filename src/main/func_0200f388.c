#include "types.h"
typedef struct { u32 *f0; u8 pad4[4]; s32 f8; s32 fc; u32 f10[2]; s32 f18; } G;
extern G data_02120b20;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02008e98(void);
extern void func_02007324(u32 *);
void func_0200f388(s32 a, s32 b) {
    G *g = (G *)(u32)&data_02120b20;
    u32 s = func_02008b2c();
    if (g->f8 != a || g->fc == 0) {
        func_02008e98();
    } else {
        if (g->f18 != b) {
            func_02008e98();
        }
        if (--g->fc == 0) {
            g->f8 = -3;
            g->f18 = 0;
            func_02007324(g->f10);
        }
    }
    *g->f0 = 0;
    func_02008b40(s);
}
