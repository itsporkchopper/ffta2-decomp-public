#include "types.h"

extern void *func_0202ba84(void *p, s32 a);
extern void func_ov000_01fff9fc(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void func_ov000_01ffee54(void *p, s32 a);
extern void func_ov000_01fffa38(void *p, s32 a);
extern void *func_02036aac(s32 a, s32 b, s32 c);

typedef struct { u8 b[0xd8]; } ED8;
typedef struct {
    u8 pad[0x150];
    ED8 e[4];
    u8 q[0x30];
    void *arr[0x20];
} P;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void *func_0202be28(P *p, s32 a)
{
    u8 *q;
    s32 i;
    func_0202ba84(p, a);
    func_ov000_01fff9fc((u8 *)p + 0x50, a);
    Curve_RelocateVectorTables((u8 *)p + 0x94, a);
    Curve_RelocateVectorTables((u8 *)p + 0xc8, a);
    Curve_RelocateVectorTables((u8 *)p + 0xfc, a);
    Curve_RelocateChannelTables((u8 *)p + 0x130, a);
    func_ov000_01ffee54((u8 *)p + 0x140, a);
    i = 0;
    goto c1;
b1:
    func_ov000_01fffa38(&p->e[i], a);
    i++;
c1:
    if (i < 4) goto b1;
    q = p->q;
    i = 0;
    goto c2;
b2:
    if (q[i] != 0) {
        p->arr[i] = func_02036aac(0, 0x54, q[i]);
    } else {
        p->arr[i] = 0;
    }
    i++;
c2:
    if (i < 0x20) goto b2;
    return (u8 *)p + 0x560;
}
