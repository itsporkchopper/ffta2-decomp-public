#include "types.h"
typedef struct { u32 *f0; u8 pad4[0x108 - 4]; u32 f108; u32 f10c; u32 f110; u32 f114; } G;
extern G data_02120b20;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(u32 *);
BOOL func_0200f55c(void) {
    G *g = (G *)(u32)&data_02120b20;
    u32 s = func_02008b2c();
    goto cond;
body:
    func_020072d4(&g->f10c);
cond:
    if (g->f114 & 4) goto body;
    func_02008b40(s);
    return *g->f0 == 0;
}
