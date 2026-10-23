#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
    u8 padc[0x18];
} O;

extern const u8 data_0211a98c[];

typedef struct { u8 a[4]; } S4;
typedef struct { u8 a[5]; } S5;

#pragma opt_strength_reduction off

extern void func_02006be8(char *out, char *fmt, s32 v);
extern void func_020b0b90(O *o, u8 v);

void func_020b0c0c(O *o, s32 base, s32 n, u32 flag, s32 val)
{
    S4 y;
    S5 x;
    char out[19];
    s32 p;
    s32 i;

    y = *(const S4 *)data_0211a98c;
    x = *(const S5 *)(data_0211a98c + 4);
    if (n == 0) {
        return;
    }
    p = 1;
    i = 0;
    goto c1;
l1:
    p = p * 10;
    i++;
c1:
    if (i < n) goto l1;
    if (val < 0) {
        return;
    }
    if (val > p - 1) {
        val = p - 1;
    }
    if (val >= 0x5f5e0ff) {
        val = 0x5f5e0ff;
    }
    if (flag & 1) {
        x.a[2] = n + 0x30;
        func_02006be8(out, (char *)&x, val);
    } else {
        y.a[1] = n + 0x30;
        func_02006be8(out, (char *)&y, val);
    }
    i = 0;
    goto c2;
l2:
    {
        s32 c = out[i];
        if (c == 0x20) {
            o->f = 0;
        } else {
            func_020b0b90(o, base + c - 0x30);
            o->f = 1;
        }
        o++;
        i++;
    }
c2:
    if (i < n) goto l2;
}
