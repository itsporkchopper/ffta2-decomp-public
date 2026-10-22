#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } data_02124774;
typedef struct G { u32 f0; u32 f4; u8 pad[0x18]; u32 f20; u32 f24; s32 f28; s32 f2c; } G;
extern G data_021247bc;
extern void func_02009b4c(u32 a, u32 b, u32 c, u32 d);
extern u32 func_0200a2e4(void);
extern void func_0200a0bc(u32 a);
extern void func_0200a278(u32 a);
void func_0201bf2c(void)
{
    u32 r;
    G *g = &data_021247bc;
    if (data_02124774.f48 == 0) return;
    func_02009b4c(g->f24, g->f28, g->f2c >= 0 ? 1 << g->f2c : 0, 0);
    r = func_0200a2e4();
    func_0200a0bc(1);
    func_0200a278(r);
}
