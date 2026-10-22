#include "types.h"

typedef struct { u8 k[6]; } K;
typedef struct { u32 w[48]; } E;
extern E data_ov013_0213c24c[];
extern u8 data_ov013_0213c250[][0xc0];
extern u8 data_ov013_0213c251[][0xc0];
extern u8 data_ov013_0213c252[][0xc0];
extern u8 data_ov013_0213c253[][0xc0];
extern u8 data_ov013_0213c254[][0xc0];
extern u8 data_ov013_0213c255[][0xc0];
extern s32 data_ov013_0213d14c;
extern s32 data_ov013_0213d16c;

#pragma opt_strength_reduction off
void func_ov013_02133088(E *a)
{
    s32 n = data_ov013_0213d14c;
    s32 i;
    for (i = 0; i < n; i++) {
        s32 m0 = 0, m1 = 0, m2 = 0, m3 = 0, m4 = 0;
        if (data_ov013_0213c250[i][0] == ((u8 *)a)[4] && data_ov013_0213c251[i][0] == ((u8 *)a)[5]) m0 = 1;
        if (m0) { if (data_ov013_0213c252[i][0] == ((u8 *)a)[6]) m1 = 1; }
        if (m1) { if (data_ov013_0213c253[i][0] == ((u8 *)a)[7]) m2 = 1; }
        if (m2) { if (data_ov013_0213c254[i][0] == ((u8 *)a)[8]) m3 = 1; }
        if (m3) { if (data_ov013_0213c255[i][0] == ((u8 *)a)[9]) m4 = 1; }
        if (m4) break;
    }
    if (i < n) return;
    data_ov013_0213c24c[n] = *a;
    data_ov013_0213d16c = 0;
    data_ov013_0213d14c++;
}
