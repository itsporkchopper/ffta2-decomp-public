#include "types.h"
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; u32 f8; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
extern struct { u32 pad[2]; u32 f8; } data_0211d2ac;
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_020850f8(u16 a, u32 *b, u32 *c);
extern u32 func_02056fb4(S *s);
void func_020af564(u32 a, u16 b)
{
    S s;
    func_02009594(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    s.f0 = 0x28;
    s.f2 = 0x30;
    s.f4 = 0;
    s.f6 = 0;
    func_020850f8(b, &s.f8, &s.f14);
    s.fc = 0;
    s.fd = 0;
    s.f10 = 3;
    s.f18 = a;
    s.f1c = b;
    data_0211d2ac.pad[0] = func_02056fb4(&s);
}
