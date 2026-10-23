#include "types.h"

typedef struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } G;
extern G data_02132634;
extern u8 data_02132abc[];
extern u8 data_02132b08[];
extern void func_02101ea8(void *p);
extern void func_0210221c(void *p, s32 a, s32 b);
extern void func_02086118(u32 a);

void func_02111900(void)
{
    G *g = &data_02132634;
    if (g->f9c == 0) return;
    g->f9c = 0;
    func_02101ea8(data_02132b08);
    func_0210221c(data_02132abc, 0, 0);
    func_02086118(data_02132634.fc);
    data_02132634.fc = 0;
}
