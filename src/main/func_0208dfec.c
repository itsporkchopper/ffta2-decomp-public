#include "types.h"


typedef struct { u8 lo : 4; u8 hi : 4; } N;
typedef struct { s16 a, b, c, d; } Rect;
typedef struct { s16 v; u16 f : 1; } Cell;
typedef struct {
    u32 f0; u8 f4; u8 pad[7];
    u32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} OO;
typedef struct {
    s16 x, y;
    u16 f4, f6, f8;
    u8 fa, fb;
    u32 w;
    Cell c[4][2];
} S;
typedef struct { u8 w, h; u16 pad; u16 pad2; u16 cnt; } Hd;
typedef struct { u8 p[0x20]; } Pp;
typedef struct { Pp *p; } Gp;
typedef struct { u8 pad[8]; u8 d[2]; u8 pad2[2]; } C12;

extern Gp *data_0212eea8;
extern void *func_0208dde0(OO *, void *);
extern u8 *func_0208b158(void *, u32, u32);
extern void func_0208de6c(void *, void *, OO *, s32);
extern void func_02009594(void *, s32, s32);
extern u8 func_02090250(s32, s32);
extern void func_02092154(s16 *, s16 *, s16 *, s32, s16, s16);
extern C12 *func_0208b124(void *, u32, u32);
extern s32 func_0208df08(S *, C12 *, s32);
extern BOOL func_0208b0bc(void *, void *);
extern void func_0208d128(s32, S *, s32);

void func_0208dfec(Hd *a, void *b)
{
    OO o;
    S s;
    struct { s16 c, bb, av; Rect r; } l;
    u16 count;
    s32 ret;
    void *r;
    u8 x;
    u8 *np;
    C12 *cp;
    u8 y, row, col;
    s32 t;
    s16 px0, px1;

    count = 0;
    r = func_0208dde0(&o, a);
    if (r == 0) return;
    *(vu32 *)0x40004a8 = (o.f0c << 26) | (o.f28 >> 3) | (o.f10 << 30) | (o.f14 << 20)
        | (o.f18 << 23) | (o.f1c << 16) | (o.f20 << 18) | (o.f24 << 29);
    *(vu32 *)0x40004a4 = ((o.f0 << 4) | 0xc0) | (o.f4 << 16);
    *(vu32 *)0x4000480 = 0x7fff;
    y = 0;
    goto ycond;
ybody:
    x = 0;
    goto xcond;
xbody:
    np = func_0208b158(a, x, y);
    if (np == 0) goto xnext;
    if (((N *)np)->lo == 0) goto xnext;
    func_0208de6c(a, r, &o, ((N *)np)->lo);
    func_02009594(&s, 0, 0x30);
    s.f8 = 0x7fff;
    s.fa = 0x1f;
    ret = func_02090250(x, y);
    func_02092154(&l.av, &l.bb, &l.c, x, ret, y);
    cp = func_0208b124(b, x, y);
    ret = func_0208df08(&s, cp, ((N *)np)->lo);
    px0 = (x << 5) + 0x10;
    px1 = ((x + 1) << 5) + 0x10;
    row = 0;
    goto rowcond;
rowbody:
    col = 0;
    goto colcond;
colbody:
    l.av = (((N *)&cp->d[row])->lo & (1 << col)) ? px1 : px0;
    s.c[col][row].v = l.av + l.c;
    if (((N *)&cp->d[row])->hi & (1 << col)) {
        s.c[col][row].f = 1;
    }
    col++;
colcond:
    if (col < s.fb) goto colbody;
    row++;
rowcond:
    if (row < 2) goto rowbody;
    l.av = (x << 5) + 0x10;
    s.y = ((l.av + l.c) >> 2) - (l.bb >> 1);
    s.x = (l.av - l.c) >> 1;
    s.x += 0x200;
    s.y += 0x100;
    s.x -= 0x10;
    s.y -= 8;
    l.r.a = s.x;
    l.r.b = s.y;
    l.r.c = s.x + 0x20;
    l.r.d = s.y + s.fb * 8;
    if (func_0208b0bc((u8 *)data_0212eea8->p + 0x20, &l.r) == 0) goto xnext;
    func_0208d128(ret, &s, 0);
    count++;
    if (count == a->cnt) return;
xnext:
    x++;
xcond:
    if (x < a->w) goto xbody;
    y++;
ycond:
    if (y < a->h) goto ybody;
}
