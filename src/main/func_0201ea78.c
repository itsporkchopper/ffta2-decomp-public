#include "types.h"

typedef struct {
    u16 f0, f2, f4, f6, f8;
    u8 fa;
    u8 fb_lo : 2;
    u8 fb_pad : 6;
    u8 pad[4];
    u16 f10;
    u16 pad2;
    u32 f14;
} G;
extern G data_02125fe4;

void func_0201ea78(void)
{
    G *g = &data_02125fe4;
    g->fa = 1;
    g->f8 = g->f2 = g->f4 = g->f6 = g->f0 = 0;
    g->fb_lo = 0;
    g->f10 = 0;
}
