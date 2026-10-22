#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } data_02124774;
typedef struct G { u32 f0; u32 f4; u8 pad[0x18]; u32 f20; u32 f24; s32 f28; s32 f2c; } G;
extern G data_021247bc;
extern u8 data_0212477c[];
extern void func_02009b4c(u32 a, u32 b, u32 c, u32 d);
extern u32 func_0200a2e4(void);
extern void func_0200a0bc(u32 a);
extern void func_0200a278(u32 a);
extern s32 func_0200781c(void *p, u32 a, u32 b);
extern void func_0201b334(s32 a);
extern void func_0201b304(u32 a);
extern void func_0201b350(s32 a);
extern void func_02009d24(u32 a, u32 b, u32 c, u32 d);
void func_0201be3c(void)
{
    G *g = &data_021247bc;
    BOOL f;
    u32 r;
    if (data_02124774.f48 == 0) return;
    f = g->f2c >= 0;
    func_02009b4c(g->f24, g->f28, f ? 1 << g->f2c : 0, 0);
    if (f) {
        r = func_0200a2e4();
        func_0200a0bc(1);
        func_0200a278(r);
        while (func_0200781c(data_0212477c, 0, 0) != 0) {
        }
    }
    if (g->f28 != 0) func_0201b334(g->f28);
    if (g->f20 != 0) func_0201b304(g->f20);
    if (f) func_0201b350(g->f2c);
    if (g->f4 == 1) func_02009d24(0, 0, 0, 0);
    g->f0 = 0;
}
