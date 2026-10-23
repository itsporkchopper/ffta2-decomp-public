#include "types.h"
typedef struct { s32 f0; s32 f4; u16 f8; u16 fa; u16 fc; u16 fe; u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 f1d; } S;
extern void func_02009594(void *, s32, s32);
extern void func_020a42d0(u16 *, S *, s32, s32);
void func_020a4600(u16 *a, u16 b, u16 c, s32 d, s32 e, u8 f, u8 g, s32 h) {
    S s;
    u16 x, y;
    func_02009594(&s, 0, 0x20);
    s.f1b = 0x1f;
    s.f18 = 0x7fff;
    s.f1c = 0x1f;
    x = a[1];
    s.f14 = x;
    y = a[2];
    s.fc = x;
    s.f16 = y;
    s.f1a = f;
    s.f8 = b;
    s.fa = c;
    s.f4 = d;
    s.fe = y;
    s.f0 = e;
    s.f1b = g;
    func_020a42d0(a, &s, h, 1);
}
