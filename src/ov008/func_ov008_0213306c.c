#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    s16 h14;
    s16 h16;
    u32 w18;
    u8 b1a;
    u8 b1b;
    u8 pad1c[4];
    u32 w20;
    u32 w24;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0xf];
    u32 w48;
} B;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w[4];
} A;

extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_020d0bf8(u32 a);
extern u32 func_020850f8(u32 a, u32 b, void *c);
extern u32 func_02055ab0(void *b, void *a);
extern void func_0205668c(u32 a, u32 b);
extern void func_0205370c(u32 a);

void func_ov008_0213306c(u32 *out, u32 arg)
{
    A a[1];
    u8 pad[0x510 - sizeof(A) - 0x400];
    u8 big[0x400];
    B b;

    func_02009594(&b, 0, 0x4c);
    b.w24 = 0;
    b.w4 = 1;
    b.w8 = 2;
    b.wc = 2;
    b.h14 = 0;
    b.h16 = -6;
    b.b1b = arg;
    b.b1a = 3;
    b.w20 = 10;
    b.b38 = 0x48;
    if (func_020d0bf8(0x4c) == 1) {
        if (func_020d0bf8(0x30) == 0) {
            b.w48 |= 8;
        }
    }
    func_02009594(a, 0, 0x510);
    a[0].b0 = 3;
    a[0].w[0] = func_020850f8(0x5e2b, 0, big + 4);
    a[0].w[1] = func_020850f8(0x5e2c, 0, big + 4);
    a[0].w[2] = func_020850f8(0x5e2d, 0, big + 4);
    if (func_020d0bf8(0x4c) == 1) {
        b.b1a = 5;
        a[0].b0 = 5;
        a[0].w[3] = func_020850f8(0x5e2e, 0, big + 4);
        a[1].w[0] = func_020850f8(0x5e2f, 0, big + 4);
    }
    *out = func_02055ab0(&b, a);
    if (func_020d0bf8(0x4c) == 1 && func_020d0bf8(0x30) == 0) {
        func_0205668c(*out, 0);
        func_0205668c(*out, 1);
        func_0205668c(*out, 2);
        func_0205668c(*out, 4);
    }
    func_0205370c(*out);
}
