#include "types.h"

typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const char data_0211dec4[];
extern s32 func_0201fa04(void);
extern void func_02006be8(char *, const char *, s32);
extern s32 func_0201fe38(char *);
extern s32 func_0201fea0(void);
extern s32 func_020427d8(void);
extern void func_0201ff60(s32, s32, s32);
extern s32 func_02020000(s32);
extern void func_0201ffe8(s32);
extern void func_0203a7b8(s32, s32, void *);
extern void func_020da5b8(void);

void func_020da5ec(T *t, s32 a)
{
    char buf[0x80];
    s32 m, h, n;

w1:
    if (func_0201fa04() <= 0) {
        t->f0c(1);
        goto w1;
    }
    func_02006be8(buf, data_0211dec4, a);
    h = func_0201fe38(buf);
    n = func_0201fea0();
    m = func_020427d8();
    func_0201ff60(h, m, n);
w2:
    if (func_02020000(h) == 0) {
        t->f0c(1);
        goto w2;
    }
    func_0201ffe8(h);
    func_0203a7b8(m, 0x800, func_020da5b8);
}
