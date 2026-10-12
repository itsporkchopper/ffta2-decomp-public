#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 h14;
    s16 h16;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0xf];
    u32 f48;
} S;

typedef struct { u8 cnt; u8 pad[3]; u32 arr[0x100]; u32 arr2[0x40]; } Z;
extern u8 *data_ov005_02138dc0;

extern u8 *func_020e89a0(void);
extern void func_02009594(void *, u32, u32);
extern void func_020850f8(u32, void *, void *);
extern void *func_02055ab0(void *, void *);
extern s32 func_ov005_02133f18(void);
extern s32 func_020d0bf8(u32);
extern void func_0205668c(void *, u32);
extern void func_0205370c(void *);

void *func_ov005_0213402c(u32 a)
{
    S s;
    Z *z;
    u8 *g;
    void *h;
    s32 r;

    g = data_ov005_02138dc0;
    z = (Z *)(g + 0x484);
    func_020e89a0();
    func_02009594(&s, 0, 0x4c);
    s.f24 = 0;
    s.f0 = 0;
    s.f4 = 1;
    s.f8 = 2;
    s.fc = 3;
    s.f10 = 0;
    s.h14 = 0;
    s.h16 = -6;
    s.b1a = 0;
    s.b1b = a;
    s.f20 = 0xb;
    s.b38 = 0x48;
    s.f48 |= 8;
    func_02009594(z, 0, 0x510);
    func_020850f8(0x3e84, &z->arr[s.b1a], (u8 *)z->arr + 0x400);
    s.b1a++;
    func_020850f8(0x3e85, &z->arr[s.b1a], (u8 *)z->arr + 0x400);
    s.b1a++;
    func_020850f8(0x3e86, &z->arr[s.b1a], (u8 *)z->arr + 0x400);
    s.b1a++;
    z->cnt = s.b1a;
    h = func_02055ab0(&s, z);
    r = func_ov005_02133f18();
    if (func_020d0bf8(0x4a) == 0) {
        func_0205668c(h, 1);
        func_0205668c(h, 2);
    }
    if (r != 0) {
        func_0205668c(h, 0);
    }
    func_0205370c(h);
    return h;
}
