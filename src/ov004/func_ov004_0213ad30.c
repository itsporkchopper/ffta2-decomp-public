#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct {
    u16 a;
    u16 b;
    s8 c;
    s8 d;
    u16 pad;
    s32 e;
} E;

typedef struct { u8 pad[0x2e]; u8 f; u8 pad2[1]; } T;
extern int func_020e8b6c(void);
extern u32 func_0201eb88(int);

#pragma opt_strength_reduction off
void func_ov004_0213ad30(void)
{
    T *tbl;
    int d;
    int k;
    u32 r;
    int q;
    int i;
    u8 v;

    tbl = *(T **)(data_ov004_0213e0c8.p + 0x958);
    if (*(s8 *)(data_ov004_0213e0c8.p + 0x96d) >= *(s32 *)(data_ov004_0213e0c8.p + 0xcc)) return;
    ((E *)(data_ov004_0213e0c8.p + 0xa10))[0].b = 0;
    k = *(s8 *)(data_ov004_0213e0c8.p + 0x96d);
    d = *(s32 *)(data_ov004_0213e0c8.p + (k + 1) * 4 + 0xf0) - *(s32 *)(data_ov004_0213e0c8.p + k * 4 + 0xf0);
    q = d * 3 / 4 - 30;
    if (q < 0) q = 0;
    i = 1;
    goto cond;
body:
    v = tbl[*(s8 *)(data_ov004_0213e0c8.p + i * 0x118 + 0x127)].f;
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x92) = v;
    *(s32 *)(data_ov004_0213e0c8.p + i * 4 + 0x98) = 0x1e;
    r = func_0201eb88(0);
    if (r % 100 < v) {
        ((s32 *)(data_ov004_0213e0c8.p + 0x98))[i] += q * v / 100;
    }
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x80) = 4;
    *(s8 *)(data_ov004_0213e0c8.p + i + 0x86) = -1;
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x8c) = 0;
    ((E *)(data_ov004_0213e0c8.p + 0xa10))[i].b = 0;
    *(s32 *)(data_ov004_0213e0c8.p + i * 4 + 0xb0) = *(s32 *)(data_ov004_0213e0c8.p + i * 4 + 0x98);
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
