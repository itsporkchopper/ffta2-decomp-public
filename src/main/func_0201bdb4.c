#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } data_02124774;
typedef struct G { u32 f0; u32 f4; u8 pad[0x1c]; u32 f24; u32 f28; u8 pad2[0x10]; u8 f3c[0x10]; u32 f4c; u32 f50; } G;
extern G data_021247bc;
extern void func_0201d5ec(void *p);
extern u32 func_0201d604(void *p);
extern s32 func_0201d5b8(void *p);
extern void func_0201be3c(void);
extern void SND_SetChannelVolume(u32 a, u32 b, u32 c);
void func_0201bdb4(void)
{
    s32 v;
    G *g = &data_021247bc;
    if (data_02124774.f48 == 0) return;
    if (g->f4 != 0) return;
    func_0201d5ec(g->f3c);
    if (g->f4c != 0 && func_0201d604(g->f3c) != 0) {
        func_0201be3c();
        return;
    }
    v = func_0201d5b8(g->f3c) >> 8;
    if (v == g->f50) return;
    SND_SetChannelVolume(g->f24, v, 0);
    g->f50 = v;
}
