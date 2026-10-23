#include "types.h"
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; u32 f8; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
extern struct { u32 pad[3]; u32 fc; } data_0211d2ac;
extern s32 data_02130174[];
extern struct { u8 pad[0x76d]; u8 f76d; } data_02130510;
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_020850f8(u32 a, u32 *b, u32 *c);
extern u32 func_02056fb4(S *s);
extern void func_02098690(u32 *t);
void func_020af650(u32 a, u32 b)
{
    S s;
    u32 t[4];
    s32 c;
    func_02009594(&s, 0, 0x28);
    s.f18 = 1;
    s.f10 = 0;
    func_02009594(t, 0, 0x10);
    c = data_02130174[10];
    s.f0 = 0x20;
    s.f2 = 0;
    s.f4 = 0;
    s.f6 = 0;
    if (c != 0) {
        func_020850f8(b, &s.f8, &s.f14);
    } else {
        t[1] = 0;
        func_02098690(t);
        if (t[1] == 0) {
            func_020850f8(0xbb8, &s.f8, &s.f14);
        } else {
            s.f8 = t[1];
            s.f14 = t[2];
        }
    }
    s.fc = 0;
    s.fd = 0;
    if (data_02130510.f76d == 1) {
        s.f10 = 5;
    } else {
        s.f10 = 1;
    }
    s.f18 = a;
    data_0211d2ac.fc = func_02056fb4(&s);
}
