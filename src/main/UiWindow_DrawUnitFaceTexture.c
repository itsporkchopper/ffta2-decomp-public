#include "types.h"

typedef struct {
    u8 pad[0xc];
    u16 hc;
} H;

typedef struct {
    u8 pad[0x85];
    u8 b85;
    u8 pad86[0x98 - 0x86];
    u32 f98_0 : 6;
    s32 f98_6 : 1;
    u32 f98_r : 25;
    u32 f9c;
    H *fa0;
} O;

extern void UiTexture_DrawPairedRectList(H *h, u32 a, u32 b, u32 c, u32 d, u32 e);

void UiWindow_DrawUnitFaceTexture(O *o, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    H *h;

    if (o == 0 || (h = o->fa0) == 0) {
        return;
    }
    if (o->f98_6 != 0) {
        return;
    }
    if (o->b85 == 0) {
        h->hc &= ~0x8000;
    } else {
        h->hc |= 0x8000;
    }
    UiTexture_DrawPairedRectList(o->fa0, a, b, c, d, e);
}
