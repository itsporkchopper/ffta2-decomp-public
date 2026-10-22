#include "types.h"
typedef struct { u16 inited; u16 pad; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; } G0200;
extern G0200 data_02120a74;
extern u32 func_0200eb30(u32, void *, u32);
extern void func_0200f19c(void);
extern void func_0200f1ac(void);
u32 func_0200eba4(u32 a) {
    u32 r = func_0200eb30(a, func_0200f19c, 0);
    data_02120a74.f24 = r;
    if (r == 0) func_0200f1ac();
    return data_02120a74.f24;
}
