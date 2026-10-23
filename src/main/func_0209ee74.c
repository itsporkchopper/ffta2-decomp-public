#include "types.h"
typedef struct { s32 a, b; } P;
extern s32 func_02094160(u32 a);
extern void func_020f5580(u32 a, P *p, u32 n);
s32 func_0209ee74(void *s, u8 *a) {
    P p;
    u32 h;
    p.a = 0;
    p.b = 0;
    h = (u16)(a[2] | (a[3] << 8));
    p.a = func_02094160(a[4]);
    func_020f5580(h, &p, 1);
    return 0x10;
}
