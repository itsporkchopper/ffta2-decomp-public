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

extern s32 data_02128fb8[];
extern void func_0201b468(u32, u32);

void func_02042350(S *s)
{
    s32 i = 1;
    goto cond;
body:
    if (s->aa4 == data_02128fb8[i]) {
        func_0201b468(i, 0);
        data_02128fb8[i] = -1;
    }
    i++;
cond:
    if (i < 0x20) goto body;
}
