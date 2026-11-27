#include "types.h"
typedef struct {
    u16 h0, h2;
    u8 p4[8];
    u32 f1 : 1; u32 f1b : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 24;
    u8 p10[0x20];
    u32 f30;
    u8 p34[0x98];
    u32 fcc;
    u32 fd0;
    u32 fd4;
    u32 fd8;
    u32 fdc;
    u16 he0;
    u16 he2;
    u16 he4;
    u8 pe6[0xc4];
    u16 h1aa;
    u32 f1ac;
} G;
extern G *gMapControl;
extern void MI_CpuFill8(void *, s32, s32);
extern void MapView_SetPosition(G *, s32, s32);
extern void Color_ResetRgbaToWhite(void *);
void Map_ResetViewAndRenderState(void)
{
    if (gMapControl == 0) return;
    MI_CpuFill8((u8 *)gMapControl + 0x20, 0, 0xf0);
    MapView_SetPosition(gMapControl, 0x180, 0xb0);
    gMapControl->f30 = 0x1000;
    gMapControl->fcc = 0;
    Color_ResetRgbaToWhite((u8 *)gMapControl + 0xd0);
    gMapControl->fd4 = 0;
    gMapControl->fdc = 0x2a000;
    gMapControl->he0 = 0x2e00;
    gMapControl->he4 = 0x1000;
    gMapControl->f1 = 1;
    gMapControl->f2 = 1;
    gMapControl->f3 = 1;
    gMapControl->f4 = 1;
    gMapControl->f6 = 1;
    gMapControl->f7 = 1;
    gMapControl->h0 = 0;
    gMapControl->h2 = 0xffff;
    gMapControl->f1ac = 0;
    gMapControl->h1aa = 0;
}
