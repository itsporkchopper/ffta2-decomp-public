#include "types.h"
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; u32 f8; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_020fa2ac(u32 a);
extern void func_020850f8(u16 a, u32 *b, u32 *c);
extern u32 func_02056fb4(S *s);
u32 func_ov004_02133bd8(u32 a, u32 b, u32 c) {
    S s;
    u32 cx = c * 8;
    u32 bx = b * 8;
    func_02009594(&s, 0, 0x28);
    s.f18 = 1;
    s.f0 = bx;
    s.f10 = 0;
    s.f2 = cx;
    s.f4 = 0;
    s.f6 = 0;
    if (a == 1) {
        s.f8 = func_020fa2ac(a);
    } else {
        func_020850f8(a, &s.f8, &s.f14);
        s.f1c = a;
    }
    s.fc = 0;
    s.fd = 0;
    s.f10 = 0;
    s.f18 = 1;
    return func_02056fb4(&s);
}
