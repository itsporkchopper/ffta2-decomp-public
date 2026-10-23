#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

extern u8 *func_0201c0fc(u32);
extern s32 data_02128fb8[];
extern s32 data_02128fb4;

s32 func_020422c4(S *s)
{
    u8 *p = func_0201c0fc(0);
    u32 b;
    s32 i;
    if (p == 0) {
        return -1;
    }
    b = p[5];
    if (b >= 0x10) {
        data_02128fb8[b] = s->aa4;
        return -1;
    }
    i = data_02128fb4 + 1;
    i = i % 15;
    data_02128fb4 = i;
    data_02128fb8[i + 1] = s->aa4;
    return i + 1;
}
