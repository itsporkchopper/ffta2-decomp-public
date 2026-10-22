#include "types.h"

typedef struct {
    u8 pad[8];
    u32 f8;
    u32 fc;
} G;

typedef struct {
    u8 pad[0x44];
    u32 f44;
} H;

extern G data_ov008_02139b40;
extern H data_ov008_02139b60;
extern u8 data_ov008_02139c48[];
extern u8 data_ov008_02139c24[];
extern u8 data_ov008_02139bfc[];
extern u8 data_ov008_02139bd8[];
extern u8 data_ov008_02139bb0[];
extern u32 data_ov008_02139b78[];

extern void func_02101f00(void *p, u32 a);
extern void func_0210221c(void *p, u32 a, u32 b);
extern void func_021025a8(void *p, u32 a, u32 b);
extern void func_02101ea8(void *p, u32 a);
extern void func_02102954(void *p, u32 a);
extern void func_02030454(u32 a);
extern void func_ov008_0213770c(void);
extern void func_0205361c(void *p);

#pragma opt_strength_reduction off
void func_ov008_02138cc0(void)
{
    s32 i;
    data_ov008_02139b40.f8 = 1;
    data_ov008_02139b40.fc = 0;
    func_02101f00(data_ov008_02139c48, 1);
    func_0210221c(data_ov008_02139c24, 0, 1);
    func_021025a8(data_ov008_02139bfc, 0, 1);
    func_02101ea8(data_ov008_02139bd8, 1);
    func_02102954(data_ov008_02139bb0, 1);
    func_02030454(data_ov008_02139b60.f44);
    func_ov008_0213770c();
    i = 0;
    goto c;
b:
    func_0205361c(&data_ov008_02139b78[i]);
    i++;
c:
    if (i < 7) goto b;
}
#pragma opt_strength_reduction reset
