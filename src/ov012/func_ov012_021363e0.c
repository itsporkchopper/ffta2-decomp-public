#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20 : 8;
    u16 pad;
    u32 f24_dummy;
} X;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 flags20;
    u16 f24;
    u16 pad26;
    void *f28;
    u32 f2c;
    u32 flags30;
} P;

typedef struct { u8 pad[0x84]; u8 f84; u8 f85; u8 pad2[2]; u16 f8a_dummy; } Q;

extern void func_02009594(void *, u32, u32);
extern u32 func_020e6010(void *);
extern void func_020e5354(void);
extern void func_ov012_0213624c(void *, u32);

void func_ov012_021363e0(u8 *o)
{
    P p;
    func_02009594(&p, 0, 0x34);
    p.f28 = o;
    if (o[0x85] == 0) {
        p.f24 = 0x90c2;
    } else if (o[0x85] == 1) {
        p.f24 = 0x90c3;
    }
    p.flags30 = (p.flags30 & ~1) | 1;
    func_02009594(&p, 0, 0x24);
    p.f0 = 1;
    p.f4 = 0;
    p.f8 = 1;
    p.fc = 0;
    p.f10 = 0x7fff;
    p.f12 = 0x7fff;
    p.f18 = 0;
    p.f1c = 1;
    p.flags20 = (p.flags20 | 8 & ~1) | 1;
    *(u32 *)(o + 0x1f8) = func_020e6010(&p);
    func_020e5354();
    *(u16 *)(o + 0x8a) = 0;
    func_ov012_0213624c(o, 1);
    o[0x84] = 3;
}
