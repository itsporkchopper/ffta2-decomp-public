#include "types.h"
typedef struct {
    u16 f0;
    u8 p2[0xa];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, rest : 24; } fl;
    u8 p10[0xa];
    u16 f1a;
    u8 p1c[4];
    s16 f20, f22, f24, f26, f28, f2a, f2c, f2e;
    s32 f30;
    u16 f34;
    u8 p36[0x4a - 0x36];
    u16 f4a;
    u8 p4c[0xc8 - 0x4c];
    struct { s32 b0 : 1, b1 : 1, rest : 30; } fc8;
    u8 pcc[0xf4 - 0xcc];
    void *ff4;
} G;
extern G *gMapControl;
extern s32 Map_IsLoaded(void);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern void Graphics_SetForcedPolygonFogEnabled(s32);
extern s32 Map_DrawBatchedLayerQuads(void *);
extern s32 Map_DrawLayerQuadsIndividually(void *);
extern void Map_DrawVisibleTileGeometry(void *, void *);
extern void Map_DrawTileGeometry(void *, void *);

void Map_DrawLayers(void)
{
    s32 n;
    vu32 *g;
    vu16 *d;
    if (Map_IsLoaded() == 0) return;
    if (gMapControl->fl.b0 == 0) return;
    Graphics_SetMapRelativeViewMatrix(gMapControl->f24, gMapControl->f26, gMapControl->f34, 0);
    g = (vu32 *)0x4000440;
    g[0] = 3;
    g[5] = 0;
    g[0] = 2;
    Graphics_SetForcedPolygonFogEnabled(gMapControl->fc8.b0);
    d = (vu16 *)0x4000060;
    *d = (*d & ~0x3000) | 4;
    *(vu16 *)0x4000340 = 0;
    *d = (*d & ~0x3000) | 8;
    gMapControl->f28 = gMapControl->f20 - gMapControl->f24;
    gMapControl->f2c = gMapControl->f28 + 0x100;
    gMapControl->f2a = gMapControl->f22 - gMapControl->f26;
    gMapControl->f2e = gMapControl->f2a + 0xc0;
    gMapControl->fc8.b1 = 0;
    if (gMapControl->fl.b7 == 0 && gMapControl->f34 == 0) {
        if (gMapControl->f30 >= 0x1000) gMapControl->fc8.b1 = 1;
    }
    n = Map_DrawBatchedLayerQuads((u8 *)gMapControl + 0x20);
    if (gMapControl->f4a != 0) {
        s32 m = Map_DrawLayerQuadsIndividually((u8 *)gMapControl + 0x20);
        if (m > n) n = m;
    }
    n++;
    Graphics_SetForcedPolygonFogEnabled(0);
    if (gMapControl->fl.b3 != 0 && gMapControl->f1a != 0) {
        g = (vu32 *)0x4000444;
        g[0] = 0;
        g[10] = 0x1000;
        g[10] = 0x1000;
        g[10] = 0x80000;
        g[11] = 0;
        g[11] = 0;
        g[11] = n;
        n++;
        Map_DrawVisibleTileGeometry((u8 *)gMapControl + 0x10, gMapControl->ff4);
        *(vu32 *)0x4000448 = 1;
    }
    if (gMapControl->fl.b2 != 0) {
        g = (vu32 *)0x4000444;
        g[0] = 0;
        g[10] = 0x1000;
        g[10] = 0x1000;
        g[10] = 0x80000;
        g[11] = 0;
        g[11] = 0;
        g[11] = n;
        Map_DrawTileGeometry((u8 *)gMapControl + 7, gMapControl->ff4);
        *(vu32 *)0x4000448 = 1;
    }
    gMapControl->fl.b7 = 0;
}
