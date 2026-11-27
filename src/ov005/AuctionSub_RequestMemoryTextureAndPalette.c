#include "types.h"

typedef struct { s16 a; s16 b; s16 c; s8 d; u8 e; } L;
typedef struct { s16 x; s16 y; s8 z; u8 pad; s16 w; s32 off; s32 pad2; u8 data[1]; } O;

extern s32 UiTexture_CreateFromPixelBuffer(L *, void *, s32, s32);
extern u8 UiTexture_AddPaletteFromMemory(s32, void *, s32);

s32 AuctionSub_RequestMemoryTextureAndPalette(O *o, s32 unused, u8 *out, s32 arg)
{
    L l;
    s32 r;
    u8 *dp;
    u8 *dp2;
    l.a = 0;
    l.b = o->x;
    l.c = o->y;
    dp = o->data;
    l.d = o->z;
    l.e = 1;
    dp2 = dp + o->off;
    r = UiTexture_CreateFromPixelBuffer(&l, dp, arg, 3);
    *out = UiTexture_AddPaletteFromMemory(r, dp2, o->w);
    return r;
}
