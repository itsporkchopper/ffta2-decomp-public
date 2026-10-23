#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { s16 x; s16 pad; s32 p4; s32 p8; void (*cb)(int); } Arg;

extern int func_020e8b6c(void);
extern u8 *func_0201db30(int, void *, int, int);
extern void func_ov004_0213a670(void);
extern void func_ov004_02134510(int);
extern void func_ov004_02134064(void);
extern void func_ov004_02139164(void);

#pragma opt_strength_reduction off
void func_ov004_0213a964(Arg *arg)
{
    u8 *pa;
    u8 buf[120];
    u8 *pb;
    int i;
    u8 *pa3;
    u8 *pa2;
    int any = 0;
    int busy;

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
    pa2 = buf + 8;
    goto c2;
b2:
    {
        s8 *flags = (s8 *)(*(u8 **)((u8 *)&data_ov004_0213e0c8 + 8) + 0x208 + 0x800);
        if (flags[i] != 0) {
            u8 *r;
            int off;
            flags[i] = 0;
            r = func_0201db30(6, func_ov004_0213a670, 0x800, arg->x);
            off = i * 20;
            *(u8 **)(r + 8) = pb + off;
            *(s32 *)(pa2 + off) = 1;
            *(s32 *)(buf + 12 + off) = 2;
            *(s32 *)(pb + off) = 0x30;
            *(s32 *)(buf + 4 + off) = i * 0x1a + 0xe;
            *(s32 *)(buf + 16 + off) = i;
            any = 1;
        }
    }
    i++;
c2:
    if (i < func_020e8b6c()) goto b2;
    if (any) func_ov004_02134510(0x4006);
    pa3 = buf + 8;
    for (;;) {
        busy = 0;
        i = 0;
        goto c3;
b3:
        if (*(s32 *)(pa3 + i * 20) != 0) busy = 1;
        i++;
c3:
        if (i < func_020e8b6c()) goto b3;
        if (busy == 0) break;
        arg->cb(1);
    }
    if (any) {
        func_ov004_02134064();
        func_ov004_02139164();
    }
}
