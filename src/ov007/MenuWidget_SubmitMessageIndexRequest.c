#include "types.h"
typedef struct {
    u32 f0, f4, f8, fc, f10;
    s16 f14, f16, f18;
    u8 f1a, f1b;
    u32 f1c, f20, f24;
    u8 pad[0x48 - 0x28];
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 g4 : 1;
    u32 gpad : 27;
    u16 h4c;
    u8 b4e;
    u8 b4f;
    u32 f50;
} S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 func_020e5f60(void *p);
extern void func_020e5354(void);

u32 MenuWidget_SubmitMessageIndexRequest(u32 a, u32 sel, u16 h)
{
    S s;
    u32 r;
    MI_CpuFill8(&s, 0, 0x54);
    s.f50 = a;
    s.h4c = h;
    s.b4e = 0x20;
    MI_CpuFill8(&s, 0, 0x4c);
    s.f24 = 0;
    s.f4 = 3;
    s.f8 = 3;
    s.f10 = 2;
    s.fc = 0;
    s.f16 = 3;
    s.f1a = 6;
    s.f20 = 0;
    s.f1b = 0;
    s.g1 = 1;
    s.g2 = 1;
    s.g4 = 1;
    switch (sel) {
    case 0:
        s.f18 = 0x90;
        break;
    case 1:
        s.f18 = 0x90;
        break;
    }
    r = func_020e5f60(&s);
    func_020e5354();
    return r;
}
