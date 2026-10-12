#include "types.h"
extern u8 *data_ov004_0213e0c8[];
extern u8 data_021318ac[][8];
extern u8 data_021318e4[];
extern s32 func_020e8b6c(void);

typedef struct { u8 pad[0x118]; } Ent;
#define EB(i, o) (*(u8 *)((u8 *)&((Ent *)((u8 * volatile *)data_ov004_0213e0c8)[2])[i] + (o)))
#define EP(i, o) (*(u8 **)((u8 *)&((Ent *)((u8 * volatile *)data_ov004_0213e0c8)[2])[i] + (o)))

#pragma opt_strength_reduction off
void func_ov004_02136ad8(void)
{
    s32 j; s32 z = 0; s32 a = 0; s32 k = 0; s32 i;
    goto c1;
b1:
    EB(k, 0x124) = z;
    j = z;
    goto c3;
b3:
    *((u8 *)&((Ent *)((u8 * volatile *)data_ov004_0213e0c8)[2])[k] + j + 0x128) = a;
    j++;
c3:
    if (j <= 3) goto b3;
    k++;
c1:
    if (k < 6) goto b1;
    i = 0;
    goto c2;
b2:
    EB(i, 0x124) = 1;
    EB(i, 0x125) = 4;
    EB(i, 0x127) = data_021318e4[i];
    EB(i, 0x126) = z;
    EP(i, 0x114) = &data_021318ac[i][0];
    EP(i, 0x118) = &data_021318ac[i][1];
    EP(i, 0x11c) = &data_021318ac[i][2];
    EP(i, 0x120) = &data_021318ac[i][3];
    i++;
c2:
    if (i < func_020e8b6c()) goto b2;
}
#pragma opt_strength_reduction reset
