#include "types.h"
typedef struct { s32 a, b, c, d; } R;
typedef struct { s16 x, y; } P;
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *BattleVisual_FindActiveDisplayByKey();
extern u8 *BattleVisual_FindNextActiveDisplayByKey(u8 *);
extern void BattleVisual_MakeDisplayOverlapRect(R *, u8 *);
extern void Rect_Union(R *, R *, R *);
void BattleVisual_CalculateDisplayOverlapOffset(u8 *a, P *b, u32 c, s16 *d)
{
    R r, t;
    u8 *x;
    u8 *n;
    MI_CpuFill8(d, 0, 6);
    x = BattleVisual_FindActiveDisplayByKey(a, c);
    if (x == 0) return;
    BattleVisual_MakeDisplayOverlapRect(&r, x + 0x20);
    n = BattleVisual_FindNextActiveDisplayByKey(x);
    goto cond;
body:
    BattleVisual_MakeDisplayOverlapRect(&t, n + 0x20);
    Rect_Union(&r, &r, &t);
    n = BattleVisual_FindNextActiveDisplayByKey(n);
cond:
    if (n != 0) goto body;
    if (r.a >= b->x) return;
    if (r.b <= b->x) return;
    if (r.c >= b->y) return;
    if (r.d > b->y) { d[1] = r.c - b->y - 16; return; }
    return;
}
