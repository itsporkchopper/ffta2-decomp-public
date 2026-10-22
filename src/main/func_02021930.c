#include "types.h"

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

typedef struct {
    u8 pad[0x1ec];
    u8 b1ec;
    u8 b1ed;
} X;

typedef struct {
    u8 pad[0x1f2];
    u16 flag : 16;
} Y;

extern struct {
    E e[32];
    s32 n;
} data_02127d0c;
extern X *data_02127d14[][4];

u32 func_02021930(s32 key)
{
    s32 i;
    X *x;

    i = 0;
    goto cond;
body:
    if (key == data_02127d0c.e[i].a) {
        x = data_02127d14[i][0];
        if (x == 0) {
            return 0;
        }
        if (((*(u16 *)((u8 *)x + 0x1f2) >> 8) & 1) == 0) {
            return 1;
        }
        switch (x->b1ed) {
        case 0:
            return 2;
        case 1:
            return 3;
        case 2:
            return 3;
        case 3:
            return 5;
        case 4:
            return 4;
        case 5:
            return 4;
        case 6:
            return 4;
        default:
            return 1;
        }
    }
    i++;
cond:
    if (i < 32) goto body;
    return 0;
}
