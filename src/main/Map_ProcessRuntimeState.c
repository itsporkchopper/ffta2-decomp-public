#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } H;
typedef struct {
    u16 f0;
    u8 p2[0xa];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, rest : 24; } fl;
    u8 p10[2];
    u16 f12;
    u8 p14[0x68 - 0x14];
    u8 f68[0x40];
    u8 fa8[0x1c];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28; } f4c;
    u8 pc8[0xf0 - 0xc8];
    void *ff0;
    u8 pf4[0x100 - 0xf4];
    H *f100;
    u8 p104[8];
    u8 *f10c;
    u8 p110[0x184 - 0x110];
    void *f184;
    u8 p188[8];
    void *f190;
    void *f194;
    u8 p198[0x1bc - 0x198];
    void *f1bc;
} G;
extern G *gMapControl;
extern s32 Map_StepResourceLoadState(void);
extern s32 Map_IsViewMoving(void);
extern void MapView_UpdateMove(void *, s16 *, s16 *);
extern void MapView_SetPosition(void *, s32, s32);
extern void Map_StepTextureAnimation(void *, void *);
extern s32 Map_StepViewScaleInterpolation(void *);
extern void Mem_Free(void *);
extern void Scene3D_ReleaseEnvironmentResources(void);
extern void Scene3D_UpdateWeatherAndBackdropState(void);
extern void Map_ResetViewAndRenderState(void);
extern void Map_ReleaseContext(void);

static inline void fr(void *p) { if (p) Mem_Free(p); }

void Map_ProcessRuntimeState(void)
{
    if (gMapControl == 0) return;
    if (gMapControl->f0 < 0x10) {
        while (Map_StepResourceLoadState() == 0) {}
    }
    switch (gMapControl->f0) {
    case 0x10: {
        s16 v[2];
        if (Map_IsViewMoving() != 0) {
            MapView_UpdateMove(gMapControl->f68, &v[1], &v[0]);
            MapView_SetPosition(gMapControl, v[1], v[0]);
        }
        if (gMapControl->fl.b4 != 0 && gMapControl->f100 != 0) {
            u8 i = 0;
            goto cond;
        body:
            Map_StepTextureAnimation(gMapControl->f10c + i * 16, gMapControl->ff0);
            i++;
        cond:
            if (i < gMapControl->f100->f8) goto body;
        }
        if (gMapControl->f4c.b1 != 0) {
            gMapControl->f4c.b1 = 0;
        } else if (gMapControl->f4c.b3 != 0) {
            if (Map_StepViewScaleInterpolation(gMapControl->fa8) != 0) gMapControl->f4c.b3 = 0;
        }
        gMapControl->f12++;
        if (gMapControl->f12 >= 0x38) gMapControl->f12 = 0;
        break;
    }
    case 0x11:
        if (gMapControl->f1bc != 0) { fr(gMapControl->f1bc); gMapControl->f1bc = 0; }
        if (*(void **)((u8 *)gMapControl + 0x1c) != 0) { fr(*(void **)((u8 *)gMapControl + 0x1c)); *(void **)((u8 *)gMapControl + 0x1c) = 0; }
        if (gMapControl->f10c != 0) { fr(gMapControl->f10c); gMapControl->f10c = 0; }
        if (gMapControl->fl.b5 != 0) { Scene3D_ReleaseEnvironmentResources(); gMapControl->fl.b5 = 0; }
        if (gMapControl->f190 != 0) { fr(gMapControl->f190); gMapControl->f190 = 0; }
        if (gMapControl->f194 != 0) { fr(gMapControl->f194); gMapControl->f194 = 0; }
        if (gMapControl->f184 != 0) { fr(gMapControl->f184); gMapControl->f184 = 0; }
        Map_ResetViewAndRenderState();
        gMapControl->f0 = 2;
        if (gMapControl->fl.b1 != 0) Map_ReleaseContext();
        break;
    }
    if (gMapControl->fl.b5 != 0) Scene3D_UpdateWeatherAndBackdropState();
}
