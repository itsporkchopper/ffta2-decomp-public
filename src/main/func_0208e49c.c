#include "types.h"
typedef struct { u32 f0; u8 f4; u8 p5[7]; u32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30; } Q;
typedef struct { s16 x; u16 b0 : 1; u16 r : 15; } V;
typedef struct { s16 x, y; u16 f4, f6, f8; u8 fa, fb; u32 fc; V v[4][2]; } O;
typedef struct { u8 lo : 4; u8 hi : 4; } N;
typedef struct { s16 v8, va, vc, pad; O o; Q q; } L;
extern s32 func_0208e32c(Q *);
extern s32 func_02090250(s32, s32);
extern void func_02092154(s16 *, s16 *, s16 *, s32, s32, s32);
extern void *func_0208b124(void *, s32, s32);
extern s32 func_0208e3b8(O *, u8 *);
extern void func_0208d128(s32, O *, s32);

void func_0208e49c(u8 *a, void *b)
{
    L l;
    s32 res;
    N *r4;
    u8 i, j;
    s32 r6;
    if (func_0208e32c(&l.q) == 0) return;
    *(vu32 *)0x40004a8 = (l.q.f0c << 26) | (l.q.f28 >> 3) | (l.q.f10 << 30) | (l.q.f14 << 20) | (l.q.f18 << 23) | (l.q.f1c << 16) | (l.q.f20 << 18) | (l.q.f24 << 29);
    *(vu32 *)0x40004ac = l.q.f30 >> (4 - (l.q.f2c == 2));
    *(vu32 *)0x40004a4 = (l.q.f0 << 4) | 0xc0 | (l.q.f4 << 16);
    *(vu32 *)0x4000480 = 0x7fff;
    r6 = a[1];
    res = func_02090250(a[0], r6);
    func_02092154(&l.vc, &l.va, &l.v8, a[0], res, r6);
    r4 = (N *)func_0208b124(b, a[0], a[1]);
    res = func_0208e3b8(&l.o, (u8 *)r4);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    {
        s32 c = a[0];
        if (((N *)((u8 *)r4 + 8))[i].lo & (1 << j)) c++;
        l.vc = c * 32 + 0x10;
    }
    l.o.v[j][i].x = l.vc + l.v8;
    if (((N *)((u8 *)r4 + 8))[i].hi & (1 << j)) l.o.v[j][i].b0 = 1;
    j++;
c2:
    if (j < l.o.fb) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    l.vc = a[0] * 32 + 0x10;
    l.o.y = ((l.vc + l.v8) >> 2) - (l.va / 2);
    l.o.x = (l.vc - l.v8) / 2;
    l.o.x += 0x200;
    l.o.y += 0x100;
    l.o.x -= 0x10;
    l.o.y -= 8;
    func_0208d128(res, &l.o, 0);
}
