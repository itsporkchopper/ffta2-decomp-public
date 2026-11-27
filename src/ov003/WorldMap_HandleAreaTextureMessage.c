#include "types.h"

typedef struct Sub { u8 pad[0x3d]; u8 f3d; } Sub;
typedef struct Obj {
    u8 pad0[0x1c]; s16 f1c; s16 f1e;
    u8 pad1[0x44 - 0x20]; Sub *p44;
    u8 pad2[0x6b - 0x48]; u8 f6b; s16 f6c; s16 f6e; u32 f70;
} Obj;
typedef struct G {
    u8 pad0[0x114]; u32 f114; s32 f118; s32 f11c; s32 f120; s32 f124;
    u8 pad1[0x8368 - 0x128]; void *f8368;
    u8 pad2[0x8376 - 0x836c]; s8 f8376; u8 pad3; u32 f8378;
} G;
extern G *gWorldMap;
extern void UiObj_SetDrawPriority(Obj *o, u32 a);
extern void UiObj_SetXYScaleF32(Obj *o, u32 a);
extern u32 Stub_ReturnZero(Obj *o, u32 a);
extern void UiTexture_DrawFullTexture(void *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void *h);

u32 WorldMap_HandleAreaTextureMessage(Obj *o, u32 *ev)
{
    u32 code = ev[0];
    switch (code) {
    case 1:
        if (o != 0) o->f70 = 0x20000;
        UiObj_SetDrawPriority(o, 0x64);
        if (o != 0) o->f6b = 1;
        break;
    case 8:
        if (gWorldMap->f8368 != 0) {
            s16 y = gWorldMap->f124;
            s16 x = gWorldMap->f120;
            if (o != 0) { o->f6c = x; o->f6e = y; }
            UiObj_SetXYScaleF32(o, gWorldMap->f114);
        }
        break;
    case 11: {
        u8 saved;
        Sub *s = o->p44;
        saved = s->f3d;
        if (gWorldMap->f8376 == 0 && gWorldMap->f8368 != 0 && gWorldMap->f8378 != 0) {
            o->f1c = gWorldMap->f118 / 4096;
            o->f1e = gWorldMap->f11c / 4096;
            UiTexture_DrawFullTexture(gWorldMap->f8368, 0, 0, 0, 0, 1, gWorldMap->f8378 & 0xff, o->p44);
            s->f3d = 0;
            UiTexture_DrawFullTexture(gWorldMap->f8368, 0, 8, 8 - 0x3f0, 0, 1, gWorldMap->f8378 & 0xff, o->p44);
            s->f3d = saved;
        }
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
