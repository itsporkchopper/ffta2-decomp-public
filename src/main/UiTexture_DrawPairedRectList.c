#include "types.h"
typedef struct { s16 x, y; u16 w, h; } R;
typedef struct { u32 f0; u32 f4; R d; R s; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 pad[3]; } B;
typedef struct { u8 pad[7]; u8 f7; u8 pad2[4]; u16 fc; } O;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern R *UiTexture_GetRect(O *o, u32 i);
extern void UiTexture_DrawTexturedQuad(O *o, B *b, u32 c, u32 d);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiTexture_DrawPairedRectList(O *o, s32 x, s32 y, s32 a3, u32 unused, u32 a4)
{
    u8 n;
    B b;
    s16 v;
    R *d;
    s32 i;
    R *s;
    if (o == 0) return;
    if ((o->fc & 4) == 0) return;
    n = o->f7;
    MI_CpuFill8(&b, 0, 0x20);
    b.f4 = a3;
    b.f1c = 0x1f;
    b.f18 = 0x7fff;
    b.f1b = 0x1f;
    i = 0;
    goto cond;
body:
    s = UiTexture_GetRect(o, i);
    d = UiTexture_GetRect(o, i + (n / 2));
    if ((o->fc & 0x8000) == 0) {
        v = d->x + x;
    } else {
        v = x - d->x - d->w;
    }
    {
    u16 H;
    u16 W;
    s32 sy;
    b.s.x = s->x;
    sy = s->y;
    b.s.y = sy;
    W = s->w;
    b.s.w = W;
    H = s->h;
    b.d.w = W;
    b.d.x = v;
    b.s.h = H;
    b.d.h = H;
    b.d.y = y - d->y;
    }
    UiTexture_DrawTexturedQuad(o, &b, a4, 0);
    i++;
cond:
    if (i < (n / 2)) goto body;
}
