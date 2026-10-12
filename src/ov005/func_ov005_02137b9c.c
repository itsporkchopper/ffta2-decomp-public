#include "types.h"

typedef struct { u8 pad0[0x48]; u8 f48[0x14]; u8 *p5c; u8 pad70[0x10]; u8 *p80; } G;
extern G *data_ov005_02138dc0;
extern void func_02011e04(u8 *, u8 *, s32);
extern void func_02101dd8(u8 *);

void func_ov005_02137b9c(s32 i)
{
    G *g = data_ov005_02138dc0;
    func_02011e04(g->p5c + 0x160, g->p80 + i * 32, 0x20);
    func_02101dd8(data_ov005_02138dc0->f48);
}
