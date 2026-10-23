#include "types.h"

typedef struct {
    u16 a;
    u8 b;
    s8 c;
    u8 f : 1;
    u8 g : 7;
    u8 pad;
} P;

extern u32 data_02131100;
extern s32 func_020e0cf0(s32 a);
extern s32 func_020e115c(void);
extern s32 func_020e1190(void);
extern u16 func_020bf400(void *s);
extern void func_020e0bfc(s32 a, s32 b);
extern void func_020e086c(u32 a);
extern void func_020a2ae8(s32 a);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020e167c(s32 a);
extern void func_020e1494(void *p);
extern void func_020e10c8(void);
extern void func_020e1708(void *p);

s32 func_020bf5e8(u8 *s, s32 n)
{
    P p;
    u16 v;
    if (func_020e0cf0(0x10) != 4) {
        return 0;
    }
    if (func_020e115c() != 0) {
        if (n == 0) {
            v = func_020bf400(s);
            if (v == 0xffff) {
                func_020e0bfc(0x10, 0);
                func_020e086c(data_02131100);
                func_020a2ae8(10);
            } else {
                func_020e086c(0);
                func_020e0bfc(0x10, 1);
                func_02009594(&p, 0, 6);
                p.a = v;
                p.f = 1;
                p.c = -16;
                func_020e167c(1);
                func_020e1494(&p);
                *(u16 *)(s + 0x7d8) = v;
                return 3;
            }
        }
    } else if (func_020e1190() != 0) {
        if (n == 0) {
            func_020e086c(data_02131100);
            func_020e10c8();
            return 6;
        }
        v = func_020bf400(s);
        if (*(u16 *)(s + 0x7d8) != v && v != 0xffff) {
            func_02009594(&p, 0, 6);
            p.b = 0xff;
            p.a = v;
            p.f = 1;
            p.c = -16;
            func_020e1708(&p);
            *(u16 *)(s + 0x7d8) = v;
            func_020e0bfc(0x10, 1);
            return 3;
        }
    }
    return 0;
}
