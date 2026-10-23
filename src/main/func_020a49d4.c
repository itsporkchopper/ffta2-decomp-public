#include "types.h"
typedef struct { s16 x, y; u16 w, h; } R;
typedef struct { u32 f0; u32 f4; R d; R s; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 pad[3]; } B;
typedef struct { u8 pad[7]; u8 f7; u8 pad2[4]; u16 fc; } O;
extern void func_02009594(void *p, u32 v, u32 n);
extern R *func_020a38e8(O *o, u32 i);
extern void func_020a42d0(O *o, B *b, u32 c, u32 d);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void func_020a49d4(O *o, s32 x, s32 y, s32 a3, u32 unused, u32 a4)
{
    B b;
    u8 n;
    s16 v;
    u16 w;
    u16 h;
    R *s;
    R *d;
    if (o == 0) return;
    if ((o->fc & 4) == 0) return;
    n = o->f7;
    func_02009594(&b, 0, 0x20);
    b.f4 = a3;
    b.f1c = 0x1f;
    b.f18 = 0x7fff;
    b.f1b = 0x1f;
    a3 = 0;
    goto cond;
body:
    s = func_020a38e8(o, a3);
    d = func_020a38e8(o, a3 + (n / 2));
    if ((o->fc & 0x8000) == 0) {
        v = d->x + x;
    } else {
        v = x - d->x - d->w;
    }
    b.s.x = s->x;
    b.s.y = s->y;
    w = s->w;
    b.s.w = w;
    b.d.w = w;
    b.d.x = v;
    h = s->h;
    b.s.h = h;
    b.d.h = h;
    b.d.y = y - d->y;
    func_020a42d0(o, &b, a4, 0);
    a3++;
cond:
    if (a3 < (n / 2)) goto body;
}
