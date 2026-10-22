#include "types.h"

typedef struct {
    s32 f0, f4, f8, fc;
    s16 f10, f12;
    s32 f14, f18, f1c;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} S;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;
extern u8 data_ov013_02138201;
extern u8 data_ov013_02138200;

extern void func_02084e74(u16 a, void *b);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_02054da8(S *a, void *b);
extern void func_02054f48(s32 a, s32 b);
extern void func_0205370c(s32 a);
extern s32 func_0205355c(s32 a);

s32 func_ov013_02134024(Self *self, u16 id)
{
    S s;
    u8 buf[0x10];
    s32 h;
    func_02084e74(id, buf);
    func_02009594(&s, 0, 0x24);
    s.f8 = 1;
    s.b3 = 1;
    s.b0 = 0;
    s.b1 = 0;
    s.fc = 2;
    s.f18 = 0;
    s.f1c = 1;
    s.f10 = 0x7fff;
    s.f12 = 0x7fff;
    s.f4 = 0;
    s.f0 = 1;
    s.f8 = 1;
    h = func_02054da8(&s, buf);
    func_02054f48(h, 0);
    func_0205370c(h);
    for (;;) {
        if (func_0205355c(h) == 2) break;
        self->cb(1);
    }
    data_ov013_02138201 = 1;
    data_ov013_02138200 = 0;
    return h;
}
