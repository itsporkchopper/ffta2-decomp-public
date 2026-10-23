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

void func_02042e4c(s32 *o, s32 *a, s32 *b, s32 t)
{
    o[0] = a[0] + ((t * (b[0] - a[0])) >> 8);
    o[1] = a[1] + ((t * (b[1] - a[1])) >> 8);
    o[2] = a[2] + ((t * (b[2] - a[2])) >> 8);
}
