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

void func_02042e9c(float *o, float *m, float *v)
{
    float v0, v1, v2, v3;
    v3 = v[3];
    v0 = v[0];
    v1 = v[1];
    v2 = v[2];
    o[0] = v3 * m[12] + (v2 * m[8] + (v0 * m[0] + v1 * m[4]));
    o[1] = v3 * m[13] + (v2 * m[9] + (v0 * m[1] + v1 * m[5]));
    o[2] = v3 * m[14] + (v2 * m[10] + (v0 * m[2] + v1 * m[6]));
    o[3] = v3 * m[15] + (v2 * m[11] + (v0 * m[3] + v1 * m[7]));
}
