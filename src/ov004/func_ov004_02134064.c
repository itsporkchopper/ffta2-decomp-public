#include "types.h"
extern u8 *data_ov004_0213e0c8;
extern u8 data_021318ac[];
extern u8 data_021318ad[];
extern u8 data_021318ae[];
extern u8 data_021318af[];
extern s32 func_020e8b6c(void);
extern void func_ov004_02133eec(u16 *map, s32 x, s32 y, s32 val, u16 base);
extern void func_ov004_02133f94(u16 *map, s32 x, s32 y, u16 v, u16 w);
typedef struct { u8 b[8]; } E8;
#pragma opt_strength_reduction off
void func_ov004_02134064(void) {
    u16 *m;
    s32 j;
    u16 *q;
    s32 t;
    s32 z;
    s32 i;
    m = *(u16 **)(data_ov004_0213e0c8 + 0x60);
    i = 0;
    goto c0;
b0:
    func_ov004_02133eec(m, 0x12, i * 2 + 10, ((E8 *)data_021318ac)[i].b[0], 0x2d0);
    func_ov004_02133eec(m, 0x15, i * 2 + 10, ((E8 *)data_021318ad)[i].b[0], 0x2d0);
    func_ov004_02133eec(m, 0x18, i * 2 + 10, ((E8 *)data_021318ae)[i].b[0], 0x2d0);
    func_ov004_02133eec(m, 0x1b, i * 2 + 10, ((E8 *)data_021318af)[i].b[0], 0x2d0);
    i++;
c0:
    if (i < func_020e8b6c()) goto b0;
    q = (u16 *)((u8 *)m + 0x300);
    z = 0;
    goto co;
ob:
    j = z;
    t = i * 2;
    goto ci;
ib:
    func_ov004_02133f94(m, j * 3 + 0x12, t + 10, *(u16 *)((u8 *)q + 0x28), *(u16 *)((u8 *)q + 0x68));
    j++;
ci:
    if (j < 4) goto ib;
    i++;
co:
    if (i < 6) goto ob;
}
