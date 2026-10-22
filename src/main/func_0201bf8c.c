#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } data_02124774;
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; s32 f28; s32 f2c; } G;
extern G data_021247bc;
extern void func_02009414(u32 a, u32 b, u32 c);
extern void func_02007b7c(u32 a, u32 b);
extern void func_02009b24(u32 a, u32 b, u32 c, u32 d);
void func_0201bf8c(void)
{
    G *g = &data_021247bc;
    if (data_02124774.f48 == 0) return;
    g->f1c = 0;
    func_02009414(0, g->fc, g->f14);
    func_02009414(0, g->f10, g->f14);
    func_02007b7c(g->fc, g->f14);
    func_02007b7c(g->f10, g->f14);
    func_02009b24(g->f24, g->f28, g->f2c >= 0 ? 1 << g->f2c : 0, 0);
}
