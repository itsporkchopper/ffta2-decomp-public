#include "types.h"

typedef struct {
    u32 a, b;
    u8 c;
    u8 x;
    u8 y;
    u8 pad;
} Info;

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad5[7];
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
} Big;

typedef struct { s16 x, y, z; } V3;
typedef struct { s16 a, b, c; } E3;
typedef struct { u32 a, b, c; } M3;
typedef struct { u8 r, g, b, a; } Col;

typedef struct { u32 x, y, z, w; } P16;

typedef struct {
    u8 pad[0x38];
    u32 f38;
    u8 pad3c[4];
    u16 f40;
    u8 pad42[2];
    u32 f44;
    u8 pad48[4];
    u32 f4c;
    u32 f50;
} S;

extern u8 gEfxScenePlaybackGateAndAuxAlphaStorage[];
extern u8 *Efx_GetSpriteFrameByIndex(u32, u32);
extern u32 Graphics_AdvancePolygonId(void);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern void Efx_GetSpriteFrameTextureInfo(u32, void *, void *);
extern void Graphics_QueueTexturedFourVertexPrimitive(void *, u32, void *, u16, void *, u32, u32, u32, u32, u32, u32, u32);

#pragma opt_strength_reduction off
void EfxAux_DrawSpriteFrame(u32 a, S *s, u32 unused, u32 flag)
{
    Info info;
    Big big;
    V3 v[4];
    M3 m[4];
    Col col;
    s32 i;
    u8 *p;
    u32 r5;

    p = Efx_GetSpriteFrameByIndex(a, s->f40);
    if (p == 0) return;
    r5 = Graphics_AdvancePolygonId();
    Color_MultiplyRgbaBytes(&col, p + 0x60, (u8 *)s + 0x3c);
    if (col.a <= 1) return;
    Efx_GetSpriteFrameTextureInfo(a, p, &info);
    big.f0 = 0;
    big.fc = info.c;
    big.f10 = 0;
    big.f14 = info.x - 3;
    big.f18 = info.y - 3;
    big.f1c = 3;
    big.f20 = 3;
    big.f24 = 0;
    big.f28 = info.a;
    big.f2c = info.c;
    big.f30 = info.b;
    i = 0;
    goto c1;
b1:
    ((E3 *)&v[0].x)[i].a = ((P16 *)p)[i].x;
    ((E3 *)&v[0].y)[i].a = ((P16 *)p)[i].y;
    ((E3 *)&v[0].z)[i].a = ((P16 *)p)[i].z;
    i++;
c1:
    if (i < 4) goto b1;
    m[0].a = *(u32 *)(p + 0x40) << info.x;
    m[0].b = *(u32 *)(p + 0x44) << info.y;
    m[1].a = *(u32 *)(p + 0x48) << info.x;
    m[1].b = *(u32 *)(p + 0x4c) << info.y;
    m[2].a = *(u32 *)(p + 0x50) << info.x;
    m[2].b = *(u32 *)(p + 0x54) << info.y;
    m[3].a = *(u32 *)(p + 0x58) << info.x;
    m[3].b = *(u32 *)(p + 0x5c) << info.y;
    if (flag != 0) {
        big.f4 = (col.a * gEfxScenePlaybackGateAndAuxAlphaStorage[4]) >> 4;
    } else {
        big.f4 = (col.a * gEfxScenePlaybackGateAndAuxAlphaStorage[5]) >> 4;
    }
    Graphics_QueueTexturedFourVertexPrimitive(&big, s->f38, v, col.r | (col.g << 5) | (col.b << 10), m, r5, s->f44, s->f4c, s->f50, 0, 0, 1);
}
