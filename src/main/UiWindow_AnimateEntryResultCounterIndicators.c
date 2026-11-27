#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } E;
typedef struct { u8 pad[0x24]; u8 b24[0x8e]; s16 hb2[4]; E e[4]; } O;
typedef struct { u8 pad[4]; u16 h4; u16 h6; u32 f8; } T;
extern T gUiWindowEntryResultCounterElementIds[];
extern const u8 gUiWindowEntryResultCounterPhaseDurationsStorage[];
extern s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 *UiElement_FindById(void *a, s32 b);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiWindow_AnimateEntryResultCounterIndicators(O *op)
{
    u8 *r;
    s32 i;
    E *e;
    T *t;
    O *o;
    s32 v;
    u32 u;
    u32 n;
    s32 h;
    o = op;
    i = 0;
    goto cond;
body:
    h = o->hb2[i];
    if (h == 0) goto next;
    e = &((E *)((u8 *)o + 0xc4))[i];
    if (e->b2 == 4) goto next;
    t = &gUiWindowEntryResultCounterElementIds[i];
    n = gUiWindowEntryResultCounterPhaseDurationsStorage[e->b2];
    switch (e->b2) {
    case 0:
        u = (u16)_s32_div_f(e->b3 << 14, n);
        break;
    case 1:
        u = (u16)_s32_div_f((n - e->b3) << 14, n);
        break;
    case 2:
        u = 0;
        break;
    }
    v = (gFxSinCosFirstQuadrantView[((s32)u >> 4) * 2] * 4) / 0x1000;
    if (h > 0) {
        r = UiElement_FindById(o->b24, t->h4);
        v = -v;
    } else {
        r = UiElement_FindById(o->b24, t->h6);
    }
    *(s16 *)(r + 0xe) = e->b1 + v;
    if (++e->b3 >= n) {
        e->b3 = 0;
        if (++e->b2 == 3) e->b2 = 0;
    }
next:
    i++;
cond:
    if (i < 4) goto body;
}
