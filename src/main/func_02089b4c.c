#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern void func_0201ee98(s32);
extern void func_0201f698(s32);
extern void func_02113fac(void);
extern s32 func_020898e8(T *t, u32 *h);
extern void func_0210da34(u32 *h);
extern void func_02113fc0(void);
extern void func_0201ee78(s32);
extern void func_0210dd04(T *t, u32 a);
extern void func_020897c4(T *t, u32 a, u32 b);

s32 func_02089b4c(T *t)
{
    u32 h;
    s32 r;
    func_0201ee98(1);
    func_0201f698(1);
    func_02113fac();
    r = func_020898e8(t, &h);
    func_0210da34(&h);
    func_02113fc0();
    func_0201f698(0);
    func_0201ee78(1);
    if (r != 0) {
        func_0210dd04(t, 0x90a7);
    } else {
        func_020897c4(t, 0x90be, 0x48);
    }
    return r;
}
