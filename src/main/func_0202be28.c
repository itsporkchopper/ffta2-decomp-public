#include "types.h"

extern void *func_0202ba84(void *p, s32 a);
extern void func_ov000_01fff9fc(void *p, s32 a);
extern void func_ov000_01fff638(void *p, s32 a);
extern void func_ov000_01fff110(void *p, s32 a);
extern void func_ov000_01ffee54(void *p, s32 a);
extern void func_ov000_01fffa38(void *p, s32 a);
extern void *func_02036aac(s32 a, s32 b, s32 c);

typedef struct { u8 b[0xd8]; } ED8;

#pragma opt_strength_reduction off
void *func_0202be28(u8 *p, u8 *a)
{
    s32 i;
    s32 store_zero;
    enum { Z_MIN = (-2147483647 - 1), Z_MAX = 2147483647 } call_zero;
    s32 kind;
    u8 *q;
    func_0202ba84(p, (s32)a);
    func_ov000_01fff9fc(p + 0x50, (s32)a);
    func_ov000_01fff638(p + 0x94, (s32)a);
    func_ov000_01fff638(p + 0xc8, (s32)a);
    func_ov000_01fff638(p + 0xfc, (s32)a);
    func_ov000_01fff110(p + 0x130, (s32)a);
    func_ov000_01ffee54(p + 0x140, (s32)a);
    i = 0;
    goto c1;
b1:
    func_ov000_01fffa38(p + 0x150 + i * 0xd8, (s32)a);
    i++;
c1:
    if (i < 4) goto b1;
    q = p + 0x4b0;
    store_zero = 0;
    call_zero = 0;
    kind = 0x54;
    i = 0;
    goto c2;
b2:
    if (q[i] == 0) {
        *(void * volatile *)(p + 0x4e0 + i * 4) = (void *)store_zero;
    } else {
        *(void **)(p + 0x4e0 + i * 4) = func_02036aac(call_zero, kind, q[i]);
    }
    i++;
c2:
    if (i < 0x20) goto b2;
    return p + 0x560;
}
