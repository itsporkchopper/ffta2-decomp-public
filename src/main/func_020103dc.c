#include "types.h"
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; s32 f28; u8 pad2c[0xc]; u32 f38; u32 f3c; u8 pad40[0x114 - 0x40]; u32 f114; } G;
extern G data_02120b20;
extern struct { u32 f0; u8 pad4[0x1c]; u32 f20; } data_02121140;
extern void func_0200f414(void);
extern u32 func_0201044c(void);
extern void func_02010630(void);
void func_020103dc(void) {
    G *g = &data_02120b20;
    if (g->f114 != 0) return;
    g->f114 = 1;
    g->f24 = 0;
    g->f20 = 0;
    g->f1c = 0;
    g->f28 = -1;
    g->f38 = 0;
    g->f3c = 0;
    data_02121140.f0 = 0;
    func_0200f414();
    data_02121140.f20 = func_0201044c();
    func_02010630();
}
