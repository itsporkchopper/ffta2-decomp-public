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
    u32 a20 : 1;
    u32 b20 : 2;
    u32 c20 : 1;
    u16 f24;
    u16 pad26;
    void *f28;
    u32 f2c;
    u32 a30 : 1;
} P;

extern void MI_CpuFill8(void *, u32, u32);
extern u32 func_020e6010(void *);
extern void func_020e5354(void);
extern void NameEntry_SetInputBlocked(void *, u32);

void NameEntry_BeginCommitMessage(u8 *o)
{
    P p;
    MI_CpuFill8(&p, 0, 0x34);
    p.f28 = o;
    switch (o[0x85]) {
    case 0:
        p.f24 = 0x90c2;
        break;
    case 1:
        p.f24 = 0x90c3;
        break;
    }
    p.a30 = 1;
    MI_CpuFill8(&p, 0, 0x24);
    p.f0 = 1;
    p.fc = 0;
    p.f18 = 0;
    p.f1c = 1;
    p.f10 = 0x7fff;
    p.f12 = 0x7fff;
    p.f4 = 0;
    p.f8 = 1;
    p.f0 = 1;
    p.c20 = 1;
    p.a20 = 1;
    *(u32 *)(o + 0x1f8) = func_020e6010(&p);
    func_020e5354();
    *(u16 *)(o + 0x8a) = 0;
    NameEntry_SetInputBlocked(o, 1);
    o[0x84] = 3;
}
