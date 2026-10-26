#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { s16 x; } Arg;

extern u8 *func_0201db30(int, void *, int, int);
extern void func_ov004_0213a350(void);

#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void func_ov004_0213a4c8(Arg *arg, int key, int c, int d)
{
    int i;
    int off;
    u8 *h;

    i = 0;
    goto c1;
b1:
    if (*(u32 *)(data_ov004_0213e0c8.p + i * 0x18 + 0xa58) != 0) {
        if (key == *(s32 *)(data_ov004_0213e0c8.p + i * 0x18 + 0xa5c)) *(u32 *)(data_ov004_0213e0c8.p + i * 0x18 + 0xa6c) = 1;
    }
    i++;
c1:
    if (i < 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    if (*(u32 *)(data_ov004_0213e0c8.p + i * 0x18 + 0xa58) == 0) goto d2;
    i++;
c2:
    if (i < 0x20) goto b2;
d2:
    off = i * 0x18;
    *(s32 *)(data_ov004_0213e0c8.p + off + 0xa5c) = key;
    *(u32 *)(data_ov004_0213e0c8.p + off + 0xa6c) = 0;
    h = func_0201db30(6, func_ov004_0213a350, 0x1000, arg->x);
    *(u8 **)(data_ov004_0213e0c8.p + off + 0xa58) = h;
    {
        u8 *q = data_ov004_0213e0c8.p + 0x258 + 0x800;
        *(u8 **)(*(u8 **)(q + off) + 8) = q + off;
    }
    *(s32 *)(data_ov004_0213e0c8.p + off + 0xa60) = c;
    *(s32 *)(data_ov004_0213e0c8.p + off + 0xa64) = d;
}
