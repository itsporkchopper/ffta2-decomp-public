#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 f1c, f20, f24, f28, f2c, f30;
    u16 f34;
} T;

typedef struct { s16 a, b, c, d; } P;

typedef struct {
    u16 cnt;
    u16 pad2;
    u32 pad4[3];
    u32 numer;
    u32 numer_h;
    u32 denom;
    u32 denom_h;
    u32 res;
} D;

extern T data_021209d0;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

void func_0200dad4(P *p)
{
    u32 s;
    if (p == 0) {
        data_021209d0.f34 = 0;
        return;
    }
    s = func_02008b2c();
    if (p->c != 0) {
        ((D *)0x4000280)->cnt = 0;
        ((D *)0x4000280)->numer = 0x10000000;
        ((D *)0x4000280)->denom = p->c;
        ((D *)0x4000280)->denom_h = 0;
        data_021209d0.f1c = p->a;
        data_021209d0.f20 = p->c;
        while (((volatile D *)0x4000280)->cnt & 0x8000) {
        }
        data_021209d0.f24 = ((D *)0x4000280)->res;
    } else {
        data_021209d0.f1c = 0;
        data_021209d0.f20 = 0;
        data_021209d0.f24 = 0;
    }
    if (p->d != 0) {
        ((D *)0x4000280)->cnt = 0;
        ((D *)0x4000280)->numer = 0x10000000;
        ((D *)0x4000280)->denom = p->d;
        ((D *)0x4000280)->denom_h = 0;
        data_021209d0.f28 = p->b;
        data_021209d0.f2c = p->d;
        while (((volatile D *)0x4000280)->cnt & 0x8000) {
        }
        data_021209d0.f30 = ((D *)0x4000280)->res;
    } else {
        data_021209d0.f28 = 0;
        data_021209d0.f2c = 0;
        data_021209d0.f30 = 0;
    }
    func_02008b40(s);
    data_021209d0.f34 = 1;
}
