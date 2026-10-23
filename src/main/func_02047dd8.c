#include "types.h"
typedef struct { u8 pad[0xc]; void (*fn)(s32); } W;
typedef struct { u8 pad0[2]; u16 h2; u8 pad4[2]; u16 h6; } A;
typedef struct { u8 pad[4]; s32 f4; s32 f8; } B;
extern u8 data_0211c128[];
extern s32 func_0201fa04(void);
extern s32 func_0201fe38(void *p);
extern s32 func_0201fea0(s32 h);
extern A *func_020427d8(s32 n);
extern void func_0201ff60(s32 a, A *b, s32 c);
extern s32 func_02020000(s32 a);
extern void func_0201ffe8(s32 a);
extern void func_0203c1b8(A *a);
extern B *func_02042724(void);
extern s32 func_020a23b8(s32 a);
extern s32 func_020a25e8(s32 a);
extern void func_0203c1c8(B *a, A *b, s32 c, s32 d);
extern s32 func_0203c210(A *a, s32 b);
extern s32 func_0203c24c(A *a, s32 b);
extern s32 func_020836e8(s32 a, s32 b);
extern void func_0201f188(A *a);

#pragma opt_lifetimes off
void func_02047dd8(B **out, W *w)
{
    s32 r6;
    s32 r7;
    B *r4;
    A *r5;
    s32 sz;
w1:
    if (func_0201fa04() <= 0) {
        w->fn(1);
        goto w1;
    }
    r6 = func_0201fe38(data_0211c128);
    sz = func_0201fea0(r6);
    r5 = func_020427d8(sz);
    func_0201ff60(r6, r5, sz);
w2:
    if (func_02020000(r6) == 0) {
        w->fn(1);
        goto w2;
    }
    func_0201ffe8(r6);
    func_0203c1b8(r5);
    r4 = func_02042724();
    r6 = func_020a23b8(r5->h2 << 4);
    func_0203c1c8(r4, r5, r6, func_020a25e8(r5->h6 << 4));
    goto c3;
b3:
    w->fn(1);
c3:
    if ((r6 = func_0203c210(r5, r4->f4)) == 0) goto b3;
    goto c4;
b4:
    w->fn(1);
c4:
    if ((r7 = func_0203c24c(r5, r4->f8)) == 0) goto b4;
    do {
        w->fn(1);
    } while (func_020836e8(r6, r4->f4) != 0 || func_020836e8(r7, r4->f8) != 0);
    func_0201f188(r5);
    *out = r4;
}
