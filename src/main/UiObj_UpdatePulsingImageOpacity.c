#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u16 h; u8 b; u8 pad; } E;
typedef struct { u8 pad[0x8a]; E e[3]; } O;
extern const s16 gFxSinCosFirstQuadrantView[];
extern const u16 gUiObjPulsingImageElementIds[];
extern void *UiElement_FindById(void *p, u32 id);
extern void UiImage_SetOpacityWeight(void *e, u32 v);
void UiObj_UpdatePulsingImageOpacity(O *o)
{
    u8 *t;
    s32 i;
    u32 v;
    u32 w;
    E *e;
    i = 0;
    goto c;
b:
    t = (u8 *)o + 0x8a;
    w = *(u16 *)(t + (i << 2));
    e = (E *)(t + (i << 2));
    v = 0;
    if (w == 0) {
        e->h = 0x24;
    } else {
        e->h = w - 1;
    }
    if (e->h < 0x18) {
        s32 x = (s32)e->h << 15;
        s32 s = gFxSinCosFirstQuadrantView[(u16)(x / 24) >> 4 << 1];
        v = ((s * 31) / 4096) & 0xff;
    }
    UiImage_SetOpacityWeight(UiElement_FindById((u8 *)o + 0x24, gUiObjPulsingImageElementIds[e->b]), v);
    i++;
c:
    if (i < 3) goto b;
}
