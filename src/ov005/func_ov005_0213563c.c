#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct { u32 x; void *p; u8 a; u8 b; u8 c; u8 d; } S;
typedef struct { u8 pad[0x10]; u8 *v; } H;

extern u8 *data_ov005_02138dc0;
extern u8 data_ov005_02138d48[];
extern u8 data_ov005_02138d6c[];
extern u8 data_ov005_02138d74[];
extern u8 data_ov005_02138d80[];
extern u8 data_ov005_02138d94[];
extern u8 data_ov005_02138da4[];
extern u8 data_ov005_02138dac[];
extern u32 data_0212f280;

extern u16 *func_0201f54c(void);
extern void func_021013f4(void);
extern u8 *func_0201f134(s32, s32, s32, s32);
extern void func_02009594(void *, u32, u32);
extern void func_ov005_02133120(s32);
extern void func_020f655c(void);
extern void func_02101bc0(void *, u32, u32);
extern s32 func_021026a4(void *);
extern s32 func_02101c54(void *);
extern void func_0210285c(void *);
extern void func_02101d1c(void *);
extern s32 func_02102900(void *);
extern s32 func_02101e54(void *);
extern H *func_0201fe48(void *, s32);
extern s32 func_0201fea0(void *);
extern void func_ov005_02133388(void *);
extern s32 func_020cae38(void);
extern s32 func_02020014(void);
extern void func_0201ffe8(void *);
extern s32 func_ov005_021355c8(void *, s32, u8 *, void *);
extern s32 func_020a3ef4(void);
extern s32 func_020d0c50(s32);
extern s32 func_020e89b4(s32);
extern u32 func_020a41dc(s32, void *, s32, s32);
extern void func_020a4768(void *);
extern u32 func_020a477c(void *);
extern u32 func_020a4850(void *, s32);
extern u8 *func_020e89a0(void);
extern s32 func_ov005_021335f8(void);
extern void func_ov005_02138b14(void *);
extern void func_ov005_02135004(s32, s32, s32);
extern void func_ov005_02133534(void *);
extern void func_020e0f28(void);
extern void func_0201f188(void *);

void func_ov005_0213563c(C *c)
{
    u8 *d;
    u8 *r4;
    H *h;
    s32 r8;
    u8 out[4];
    S s;
    s32 one;
    s32 i;

    if (*func_0201f54c() != 6) func_021013f4();
    data_ov005_02138dc0 = func_0201f134(6, 0x994, 3, 1);
    func_02009594(data_ov005_02138dc0, 0, 0x994);
    func_ov005_02133120(6);
    func_020f655c();
    d = data_ov005_02138dc0;
    func_02009594(d + 0x160, 0, 0x28);
    *(s32 *)(d + 0x17c) = -1;
    *(s32 *)(d + 0x180) = 5;
    func_02101bc0(data_ov005_02138dc0 + 0x160, 0x52, 2);
    d = data_ov005_02138dc0;
    func_02009594(d + 0x188, 0, 0x24);
    *(s32 *)(d + 0x1a0) = -1;
    *(s32 *)(d + 0x1a4) = 5;
    func_02101bc0(data_ov005_02138dc0 + 0x188, 0x51, 2);
    one = 1;
    for (;;) {
        if (func_021026a4(data_ov005_02138dc0 + 0x160) && func_02101c54(data_ov005_02138dc0 + 0x188)) break;
        c->cb(one);
    }
    func_0210285c(data_ov005_02138dc0 + 0x160);
    func_02101d1c(data_ov005_02138dc0 + 0x188);
    one = 1;
    for (;;) {
        if (func_02102900(data_ov005_02138dc0 + 0x160) && func_02101e54(data_ov005_02138dc0 + 0x188)) break;
        c->cb(one);
    }
    h = func_0201fe48(data_ov005_02138d48, 6);
    r4 = h->v;
    r8 = func_0201fea0(h);
    func_ov005_02133388(c);
    one = 1;
    for (;;) {
        if (func_020cae38() && func_02020014()) break;
        c->cb(one);
    }
    func_0201ffe8(h);
    *(s32 *)(data_ov005_02138dc0 + 0x3e0) = func_ov005_021355c8(r4, r8, out, data_ov005_02138d6c);
    one = 1;
    for (;;) {
        if (func_020a3ef4()) break;
        c->cb(one);
    }
    *(s32 *)(data_ov005_02138dc0 + 0x34) = -1;
    *(s32 *)(data_ov005_02138dc0 + 0x3e8) = func_020e89b4(func_020d0c50(0x16));
    func_020a41dc(0, data_ov005_02138d74, 3, 0);
    func_020a41dc(0, data_ov005_02138d80, 3, 0);
    func_020a41dc(0, data_ov005_02138d94, 3, 0);
    one = 1;
    for (;;) {
        if (func_020a3ef4()) break;
        c->cb(one);
    }
    func_020a4768(&s);
    s.p = data_ov005_02138da4;
    s.a = 1;
    s.b = 1;
    s.c = 3;
    s.d = 2;
    *(u32 *)(data_ov005_02138dc0 + 0x38) = func_020a477c(&s);
    data_0212f280 = func_020a4850(data_ov005_02138dac, 2);
    one = 1;
    for (;;) {
        if (func_020a3ef4()) break;
        c->cb(one);
    }
    func_020e89a0();
    if (func_ov005_021335f8() != 0) {
        i = 0;
        goto lc;
    lb:
        (data_ov005_02138dc0 + i)[0x3d4] = 1;
        i++;
    lc:
        if (i < 5) goto lb;
    }
    func_ov005_02138b14(c);
    func_ov005_02135004(*(s32 *)(data_ov005_02138dc0 + 0x15c), 1, 0);
    func_ov005_02133534(c);
    func_020e0f28();
    func_0201f188(r4);
}
