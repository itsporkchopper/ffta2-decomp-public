#include "types.h"
typedef struct { s32 a, b, c, d; } R;
typedef struct { s16 x, y; } P;
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *func_020ee9d4();
extern u8 *func_020ee9e4(u8 *);
extern void func_020ee69c(R *, u8 *);
extern void Rect_Union(R *, R *, R *);
void BattleVisual_CalculateDisplayOverlapOffset(u8 *a, P *b, u32 c, s16 *d)
{
    R r, t;
    u8 *x;
    u8 *n;
    MI_CpuFill8(d, 0, 6);
    x = func_020ee9d4(a, c);
    if (x == 0) return;
    func_020ee69c(&r, x + 0x20);
    n = func_020ee9e4(x);
    goto cond;
body:
    func_020ee69c(&t, n + 0x20);
    Rect_Union(&r, &r, &t);
    n = func_020ee9e4(n);
cond:
    if (n != 0) goto body;
    if (r.a >= b->x) return;
    if (r.b <= b->x) return;
    if (r.c >= b->y) return;
    if (r.d > b->y) { d[1] = r.c - b->y - 16; return; }
    return;
}
