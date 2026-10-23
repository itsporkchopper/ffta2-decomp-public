#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3;
    u8 pad4[10];
    u16 fe;
    u8 pad10[12];
    u8 f1c, f1d, f1e, f1f, f20;
    u8 pad21[3];
} S;

typedef struct {
    u8 pad[4];
    u16 f4;
    u16 f6;
    u8 f8;
    u8 pad9[15];
    u16 f18;
} R;

extern void func_02009594(void *, s32, s32);
extern s32 func_020b4e18(void *, s32);
extern u8 func_020b8d64(u8, u16);
extern void *func_020ba268(u8, u8);
extern void *func_02093ea4(S *);
extern void func_020ba740(void *);
extern void func_020b8644(void *, s32);

static inline BOOL bit(void *p, u32 m)
{
    return (func_020b4e18(p, 8) & m) != 0;
}

void *func_02098554(void *a, u8 b, u8 c, u8 d)
{
    S s;
    void *p;
    void *q;
    R *r;
    s32 fl;
    func_02009594(&s, 0, 0x24);
    s.fe = 1;
    s.f1 = 0x80;
    s.f1c = b;
    s.f1d = c;
    s.f1e = d;
    s.f1f = 1;
    s.f20 = 0;
    s.f3 = func_020b4e18(a, 0xe);
    s.f3 = func_020b8d64(s.f3, s.fe);
    p = func_020ba268(b, c);
    fl = 0;
    if (bit(p, 0x20)) {
        if (bit(p, 0x1000)) fl = 1;
    }
    if (fl != 0) {
        func_020b4e18(p, 1);
        s.f20 = ((R *)p)->f8;
        ((R *)p)->f8 = 0;
    }
    q = func_02093ea4(&s);
    func_020ba740(q);
    func_020b8644(q, 0);
    r = (R *)func_020b4e18(q, 1);
    r->f4 = func_020b4e18(q, 0x1d);
    r->f6 = 0;
    r->f18 = 0xff;
    return q;
}
