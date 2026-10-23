#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char data_0211c524[];
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void func_0206ebdc(s32 a);
extern s32 func_020643cc(u8 *a, s32 b);
extern void func_020642b0(u8 *a, s32 b, s32 c);
s32 func_02069108(void *self)
{
    s32 a;
    s32 t;
    func_01ff9218(self, data_0211c524, &a);
    func_0206ebdc(a);
    t = 1;
    goto c1;
b1:
    ((V *)*(u32 *)(func_020672ec() + 0xc000 + 0x90c))->f0c(t);
c1:
    if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, a) == 0) goto b1;
    func_020642b0(func_020672ec() + 0x1b8 + 0x9c00, a, 0);
    t = 1;
    goto c2;
b2:
    ((V *)*(u32 *)(func_020672ec() + 0xc000 + 0x90c))->f0c(t);
c2:
    if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, a) == 0) goto b2;
    return 2;
}
