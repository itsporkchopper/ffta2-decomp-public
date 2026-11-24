#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 f8_0 : 8;
    u32 f8_1 : 8;
    u32 f8_2 : 3;
    u32 t : 3;
    u32 f22 : 1;
    u32 f23 : 1;
    u32 f24 : 2;
    u32 f26 : 1;
    u32 f27 : 1;
    u32 f28 : 1;
    u32 f29 : 1;
    u32 f30 : 1;
    u32 f31 : 1;
    s16 sc;
    s16 se;
    u16 h10;
    u16 h12;
    u8 pad14[4];
    s32 f18;
} El;

typedef struct {
    u32 f0;
    El **arr;
    u32 n;
    u8 padc[0xc];
    s32 f18;
} A;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
    u8 pad2c[8];
    s32 f34;
    s32 f38;
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 b3f;
} B;

typedef struct {
    s16 x, y, w, h;
} R;

typedef struct {
    u8 pad0[8];
    u16 h8;
    u16 ha;
    u8 padc[8];
    u16 h14;
    u8 pad16[0x18];
    u16 h2e;
} W;

typedef struct {
    R r;
    W w;
} L;

extern void func_020573dc(R *r);
extern void UiElement_InvokeDrawCallback(El *e, B *b);
extern void UiText_DrawElement(El *e, B *b);
extern void UiImage_DrawQuad(El *e, B *b, W *w);

void UiElements_Draw(A *a, B *b, s32 dx, s32 dy, s32 mode)
{
    L l;
    El *e;
    u32 i;
    s32 m;
    s32 x;
    s32 y;

    if (b->b3c <= 4) {
        return;
    }
    i = 0;
    l.w.h8 = 0;
    l.w.ha = 0;
    l.w.h14 = 0;
    l.w.h2e = 0;
    x = b->f24 + dx;
    y = b->f28 + dy;
    m = *(volatile s32 *)&mode;
    goto cond;
body:
    e = a->arr[i];
    if (e->f22 == 0) goto next;
    l.r.x = x + e->sc;
    l.r.y = y + e->se;
    l.r.w = l.r.x + e->h10;
    l.r.h = l.r.y + e->h12;
    if (m == 0x1000) {
        if (l.r.x < 0x100 && l.r.y < 0xc0 && l.r.w > 0 && l.r.h > 0) goto draw;
        b->f38++;
        b->f34 -= 100;
        goto next;
    }
draw:
    b->b3e = (s32)(b->b3c * e->f8_0) >> 7;
    b->b3f = (s32)(b->b3d * e->f8_1) >> 7;
    if (b->b3e == 0) goto next;
    if (e->f27) {
        b->b3f = b->b3f >> 1;
    }
    switch (e->t) {
    case 0:
        break;
    case 1:
        if (e->f30) {
            func_020573dc(&l.r);
        }
        if (e->f31) {
            a->f18 = b->f34;
        }
        if (e->f18 != 0) {
            UiElement_InvokeDrawCallback(e, b);
        }
        break;
    case 3:
        UiText_DrawElement(e, b);
        break;
    case 2:
        UiImage_DrawQuad(e, b, &l.w);
        break;
    case 4:
        break;
    }
    b->f38++;
    b->f34 -= 100;
next:
    i++;
cond:
    if (i < a->n) goto body;
}
