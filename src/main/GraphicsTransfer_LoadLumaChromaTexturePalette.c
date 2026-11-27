#include "types.h"

typedef struct { s32 k; u8 pad[28]; } E;

extern struct { u8 pad[0x2b6]; u8 f2b6; u8 f2b7; } gGraphicsCurrentScreenFadeValues;
extern E gGraphicsFirstActorPaletteTransformAddress[];
extern u16 gGraphicsLumaChromaPaletteUploadStorage[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 Color_CalculateLumaFx32(s32 a, s32 b, s32 c);
extern void Color_ConvertLumaChromaToBgr555(s32 a, s32 b, s32 c, u8 *r, u8 *g, u8 *bl);
extern void DC_FlushRange(void *p, u32 n);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(void *p, u32 d, u32 n);
extern void GX_EndLoadTexPltt(void);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void GraphicsTransfer_LoadLumaChromaTexturePalette(u16 *src, u32 dst, u32 n)
{
    s32 i;
    u8 r;
    u8 g;
    u8 b;
    s32 n1;
    s32 red, green, blue;

    if (gGraphicsCurrentScreenFadeValues.f2b7 != 1 || n != 0x40) {
        return;
    }
    i = 0;
    goto c1;
b1:
    if (dst == gGraphicsFirstActorPaletteTransformAddress[i].k) {
        return;
    }
    i++;
c1:
    if (i < gGraphicsCurrentScreenFadeValues.f2b6) goto b1;
    MI_CpuFill8(gGraphicsLumaChromaPaletteUploadStorage, 0, n);
    i = 0;
    goto c2;
b2:
    red = ((volatile u16 *)src)[i] & 0x1f;
    r = red;
    green = ((((volatile u16 *)src)[i] & 0x3e0) >> 5) & 0xff;
    g = green;
    blue = ((((volatile u16 *)src)[i] & 0x7c00) >> 10) & 0xff;
    b = blue;
    Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(red, green, blue), -0x2d2b, 0x1bbb, &r, &g, &b);
    gGraphicsLumaChromaPaletteUploadStorage[i] = r | (g << 5) | (b << 10);
    i++;
c2:
    if (i < n / 2) goto b2;
    DC_FlushRange(gGraphicsLumaChromaPaletteUploadStorage, 0x40);
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(gGraphicsLumaChromaPaletteUploadStorage, dst, n);
    GX_EndLoadTexPltt();
}
