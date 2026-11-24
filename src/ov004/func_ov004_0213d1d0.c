#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u32 w[24]; } Blk;
extern u8 gAuction[];
extern Blk data_ov004_0213dd8c;
extern void func_020ca704(void *);
extern void func_020ca730(void *, void *, s32);
extern void HitRects_Register(void *);

void func_ov004_0213d1d0(void)
{
    Blk blk = data_ov004_0213dd8c;
    s32 i;
    func_020ca704(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
    i = 0;
    goto c;
b:
    func_020ca730(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00, (u8 *)&blk + i * 16, 4);
    i++;
c:
    if (i < 6) goto b;
    HitRects_Register(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
}
