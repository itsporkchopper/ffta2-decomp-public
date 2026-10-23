#include "types.h"
typedef struct { u32 f0; u8 f4; u8 p5[7]; u32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30; } Q;
typedef struct { s16 x; u16 b0 : 1; u16 r : 15; } V;
typedef struct { u16 b0 : 1; u16 r : 15; } W;
typedef struct { s16 x, y; u16 f4, f6, f8; u8 fa, fb; u32 fc; V v[4][2]; } O;
typedef struct { u8 lo : 4; u8 hi : 4; } N;
extern s32 func_0208e32c(Q *);
extern s32 func_02090250(s32, s32);
extern void func_02092154(s16 *, s16 *, s16 *, s32, s32, s32);
extern void *func_0208b124(void *, s32, s32);
extern s32 func_0208e3b8(O *, u8 *);
extern void func_0208d128(s32, O *, s32);

#pragma opt_loop_invariants off
void func_0208e49c(u8 *a, void *b)
{
    Q q;
    O o;
    s16 vc;
    s16 va;
    s16 v8;
    s32 res;
    N *r4;
    u8 i;
    u8 j;
    s32 r6;
    if (func_0208e32c(&q) == 0) return;
    *(vu32 *)0x40004a8 = (q.f28 >> 3) | (q.f0c << 26) | (q.f10 << 30) | (q.f14 << 20) | (q.f18 << 23) | (q.f1c << 16) | (q.f20 << 18) | (q.f24 << 29);
    *(vu32 *)0x40004ac = q.f30 >> (4 - (q.f2c == 2));
    *(vu32 *)0x40004a4 = (q.f4 << 16) | (q.f0 << 4) | 0xc0;
    *(vu32 *)0x4000480 = 0x7fff;
    r6 = a[1];
    res = func_02090250(a[0], r6);
    func_02092154(&vc, &va, &v8, a[0], res, r6);
    r4 = (N *)func_0208b124(b, a[0], a[1]);
    res = func_0208e3b8(&o, (u8 *)r4);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    {
        s32 c;
        if (((N *)((u8 *)r4 + 8))[i].lo & (1 << j)) c = a[0] + 1; else c = a[0];
        vc = (s16)(c * 32 + 0x10);
    }
    ((V *)((u8 *)o.v + j * 8 + i * 4))->x = vc + v8;
    if (((N *)((u8 *)r4 + 8))[i].hi & (1 << j)) ((W *)((u8 *)o.v + 2 + j * 8 + i * 4))->b0 = 1;
    j++;
c2:
    if (j < o.fb) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    vc = a[0] * 32 + 0x10;
    o.x = (vc - v8) >> 1;
    o.y = ((vc + v8) >> 2) - (va >> 1);
    o.x += 0x200;
    o.y += 0x100;
    o.x -= 0x10;
    o.y -= 8;
    func_0208d128(res, &o, 0);
}
