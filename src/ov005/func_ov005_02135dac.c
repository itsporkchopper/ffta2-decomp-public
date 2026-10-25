#include "types.h"
#pragma opt_lifetimes off

typedef struct { u8 pad[8]; s32 a; s32 b; } G;

extern G *data_ov005_02138dc0;
extern u8 *func_020cb7a8(s32);
extern void func_ov005_02135c10(s32);
extern void func_ov005_02135ca4(s32);
extern void func_ov005_02135cd4(s32, s32);

void func_ov005_02135dac(s32 k)
{
    s32 i;
    u8 *e;
    u8 *a;
    a = func_020cb7a8(*(s32 *)((u8 *)data_ov005_02138dc0 + 0x3e8));
    data_ov005_02138dc0->a = a[6];
    data_ov005_02138dc0->b = a[7];
    func_ov005_02135c10(0x20);
    func_ov005_02135ca4(a[8]);
    func_ov005_02135ca4(a[9]);
    func_ov005_02135ca4(a[10]);
    func_ov005_02135ca4(a[11]);
    i = 0;
    goto c1;
b1:
    e = func_020cb7a8(i);
    if (a[0] == e[0xd]) {
        func_ov005_02135cd4(e[8], k);
        func_ov005_02135cd4(e[9], k);
        func_ov005_02135cd4(e[10], k);
        func_ov005_02135cd4(e[11], k);
        goto o1;
    }
    i++;
c1:
    if (i < 8) goto b1;
o1:
    i = 0;
    goto c2;
b2:
    e = func_020cb7a8(i);
    if (a[0] == e[0xe]) {
        func_ov005_02135cd4(e[8], k);
        func_ov005_02135cd4(e[9], k);
        func_ov005_02135cd4(e[10], k);
        func_ov005_02135cd4(e[11], k);
        return;
    }
    i++;
c2:
    if (i < 8) goto b2;
}
