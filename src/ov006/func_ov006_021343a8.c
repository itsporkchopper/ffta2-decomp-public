#include "types.h"

typedef struct S {
    s16 x;
    s16 y;
    s16 h4;
    s8 b6;
    u8 pad7;
    u32 f8;
    u8 bc;
    u8 bd;
    u8 pade[2];
    u32 f10;
    u32 f14;
    u32 f18;
    u16 f1c;
    u8 pad1e[10];
} S;

extern void func_02009594(void *, u32, u32);
extern u32 func_020fa2ac(u32, u32 *);
extern void func_020850f8(u16, u32 *, u32 *);
extern void func_02056fb4(S *);

void func_ov006_021343a8(u32 a, s32 b, s32 c)
{
    S s;
    func_02009594(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    s.x = b << 3;
    s.y = c << 3;
    s.h4 = 0;
    s.b6 = 0;
    if (a == 1) {
        s.f8 = func_020fa2ac(a, 0);
    } else {
        func_020850f8(a, &s.f8, &s.f14);
        s.f1c = a;
    }
    s.bc = 0;
    s.bd = 0;
    s.f10 = 0;
    s.f18 = 1;
    func_02056fb4(&s);
}
