#pragma opt_propagation off
#include "types.h"
typedef struct { u32 f0; void *f4; } P;
typedef struct { u8 b[27]; } S27;
typedef struct { u16 f0; u16 pad; P *f4; } O;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const S27 data_0211e39c;
extern const char data_0211e3b8[];
extern void func_02009594(void *, u32, u32);
extern s32 func_0201fa04(void);
extern void func_02006be8(char *, const char *, s32);
extern void *func_0201fe38(char *);
extern u32 func_0201fea0(void *);
extern u16 *func_020427d8(u32);
extern void func_0201ff60(void *, void *, u32);
extern s32 func_02020000(void *);
extern void func_0201ffe8(void *);
extern u32 func_0203c1b8(void *);
extern P *func_02042724(u32);
extern u32 func_020a23b8(u32);
extern void func_0203c1c8(P *, void *, u32, u32);
extern void *func_0203c210(void *, void *);
extern s32 func_020836e8(void *, void *);
extern void func_0201f188(void *);
void func_020ecbb0(O *o, s32 b, T *t, u32 d)
{
    char buf[0x104];
    void *h;
    u32 n;
    u16 *r4;
    void *r9;
    func_02009594(o, 0, 0x148);
    while (func_0201fa04() <= 0) ;
    if (b < 0) {
        S27 *dst = (S27 *)buf; const S27 *src = &data_0211e39c; *dst = *src;
    } else {
        func_02006be8(buf, data_0211e3b8, b + 1);
    }
    h = func_0201fe38(buf);
    n = func_0201fea0(h);
    r4 = func_020427d8(n);
    func_0201ff60(h, r4, n);
    for (;;) {
        if (func_02020000(h) != 0) break;
        t->f0c(1);
    }
    func_0201ffe8(h);
    n = func_0203c1b8(r4);
    o->f4 = func_02042724(n);
    func_0203c1c8(o->f4, r4, func_020a23b8(r4[1] << 4), d);
    goto c1;
b1:
    t->f0c(1);
c1:
    r9 = func_0203c210(r4, o->f4->f4);
    if (r9 == 0) goto b1;
b2:
    t->f0c(1);
    if (func_020836e8(r9, o->f4->f4) != 0) goto b2;
    func_0201f188(r4);
    if (b < 0) o->f0 = 2;
    else o->f0 = 1;
}
