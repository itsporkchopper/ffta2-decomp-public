#include "types.h"

typedef struct { u8 pad[4]; s8 value; u8 tail[7]; } Row;
typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { s16 x; s16 pad; s32 p4; s32 p8; void (*cb)(int); } Arg;

extern int func_020e8b6c(void);
extern u8 *func_0201db30(int, void *, int, int);
extern void func_ov004_0213a670(void);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_ov004_0213a7ac(Arg *arg)
{
    u8 buf[120];
    u8 *pb;
    u8 *pa;
    int i;
    int f;
    int w;
    int cur;

    i = 0;
    pa = buf + 8;
    goto c1;
b1:
    *(s32 *)(pa + i * 20) = 0;
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
    i = 0;
    pb = buf;
    goto c2;
b2:
    cur = ((Row *)(data_ov004_0213e0c8.p + 0xa10))[i].value;
    w = -1;
    f = 0;
    if (cur == 0) { w = 3; f = 1; }
    if (cur == 1) w = 4;
    if (cur == 2) w = 5;
    if (w >= 0) {
        u8 *r = func_0201db30(6, func_ov004_0213a670, 0x800, arg->x);
        int off = i * 20;
        *(u8 **)(r + 8) = pb + off;
        *(s32 *)(buf + 8 + off) = 1;
        *(s32 *)(buf + 12 + off) = w;
        *(s32 *)(pb + off) = 0x30;
        *(s32 *)(buf + 4 + off) = i * 0x1a + 0xe;
        *(s32 *)(buf + 16 + off) = i;
    }
    *(u8 *)(data_ov004_0213e0c8.p + 0x8c + i) = 0;
    if (f) {
        *(u8 *)(data_ov004_0213e0c8.p + 0x80 + i) = 3;
        *(u32 *)(data_ov004_0213e0c8.p + 0x98 + i * 4) = 0x3c;
        *(u32 *)(data_ov004_0213e0c8.p + 0xb0 + i * 4) = 0x3c;
        *(u8 *)(data_ov004_0213e0c8.p + 0x8c + i) = 1;
    }
    i++;
c2:
    if (i < func_020e8b6c()) goto b2;
    for (;;) {
        f = 0;
        i = 0;
        goto c3;
b3:
        if (*(s32 *)(pa + i * 20) != 0) f = 1;
        i++;
c3:
        if (i < func_020e8b6c()) goto b3;
        if (f == 0) return;
        arg->cb(1);
    }
}
