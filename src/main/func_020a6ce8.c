#include "types.h"
typedef struct { u8 p[0x6b8]; u32 f6b8; } G;
extern G data_02130510;
extern u8 data_02130bbc[];
typedef struct { u8 f0, f1, f2, f3, f4; u8 p[0xd]; u8 f12; } O;
extern void *func_020b4e18(u32 a, u32 b);
extern void func_02009650(void *s, void *d, u32 n);
extern void func_02009594(void *d, u32 v, u32 n);
extern O *func_020cb3bc(u32 id);
extern s32 func_02048a78(u32 id);
extern void func_020a6c48(O *o);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_020a6ce8(u32 a, s32 b)
{
    s32 i;
    u16 *q;
    u8 buf[9];
    if (a == 0) return;
    if (b == 0 && a == data_02130510.f6b8) return;
    data_02130510.f6b8 = a;
    func_02009650(func_020b4e18(a, 0x13), data_02130bbc, 9);
    q = func_020b4e18(a, 0x25);
    i = 0;
    goto c1;
b1:
    {
        O *o = func_020cb3bc(q[i]);
        if (q[i] != 0 && o != 0) {
            u32 f = o->f12;
            if (f >= 1 && f <= 0x27) func_020a6c48(o);
        }
    }
    i++;
c1:
    if (i < 5) goto b1;
    func_02009594(buf, 0, 9);
    i = 0;
    goto c2;
b2:
    {
        O *o = func_020cb3bc(q[i]);
        if (q[i] != 0 && o != 0 && func_02048a78(q[i]) == 0) {
            if (o->f4 != 0) buf[o->f4] = 1;
        }
    }
    i++;
c2:
    if (i < 5) goto b2;
    i = 0;
    goto c3;
b3:
    if (buf[i] == 1) {
        if (data_02130bbc[i] <= 1) data_02130bbc[i] = 2;
    }
    i++;
c3:
    if (i < 9) goto b3;
}
