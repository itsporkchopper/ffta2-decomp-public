#include "types.h"
extern u32 gAuctionTextureNames[];
extern s32 UiTexture_CreateFromPixelBuffer(void *a, void *b, u32 c, s32 d);
extern u8 UiTexture_AddPaletteFromMemory(s32 a, void *b, s32 c);
typedef struct { s16 a; s16 b; s8 c; u8 pad; s16 d; s32 e; u32 pad2; } S;
typedef struct { s16 a, b; s16 c; s8 d, e; } Loc;
s32 Auction_CreateTextureFromMemory(S *p, s32 unused, u8 *out, s32 idx)
{
    u8 *q;
    u32 t;
    s32 r;
    Loc l;
    l.a = 0;
    t = gAuctionTextureNames[idx];
    l.b = p->a;
    l.c = p->b;
    l.d = p->c;
    l.e = 1;
    q = (u8 *)p + 0x10;
    q += p->e;
    r = UiTexture_CreateFromPixelBuffer(&l, (u8 *)p + 0x10, t, 1);
    *out = UiTexture_AddPaletteFromMemory(r, q, p->d);
    return r;
}
