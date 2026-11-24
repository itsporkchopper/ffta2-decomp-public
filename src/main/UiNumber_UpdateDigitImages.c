#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
    u8 padc[0x18];
} O;



typedef struct { u8 a[4]; } S4;
typedef struct { u8 a[5]; } S5;
extern S4 data_0211a98c;

#pragma opt_strength_reduction off

extern void OS_SPrintf(char *out, char *fmt, s32 v);
extern void UiImage_SetTextureRectIndex(O *o, u8 v);

void UiNumber_UpdateDigitImages(O *o, s32 base, s32 n, u32 flag, s32 val)
{
    S4 y;
    S5 x;
    char out[19];
    s32 p;
    s32 i;

    y = data_0211a98c;
    x = *(S5 *)((u8 *)&data_0211a98c + 4);
    p = 1;
    if (n == 0) {
        return;
    }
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
        OS_SPrintf(out, (char *)&x, val);
    } else {
        y.a[1] = n + 0x30;
        OS_SPrintf(out, (char *)&y, val);
    }
    i = 0;
    goto c2;
l2:
    {
        s32 c = out[i];
        if (c == 0x20) {
            o->f = 0;
        } else {
            UiImage_SetTextureRectIndex(o, base + c - 0x30);
            o->f = 1;
        }
        o++;
        i++;
    }
c2:
    if (i < n) goto l2;
}
