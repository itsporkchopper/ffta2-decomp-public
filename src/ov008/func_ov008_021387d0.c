#include "types.h"

typedef struct {
    u8 pad[0x11];
    u8 f11;
} S;

extern S data_ov008_02139b60;
extern u8 data_ov008_02139b6a[];
extern u16 data_ov008_02139b94[];
extern u32 data_ov008_02139b78[];
extern s16 data_ov008_02139c6c[];
extern s16 data_ov008_02139c6e[];

extern s32 func_02085498(u32 id, u32 b);
extern void func_02102d6c(void *a, u32 b, s32 c, s32 d, u32 e, void *f, u32 g);
extern void func_0205361c(void *p);

#pragma opt_strength_reduction off
void func_ov008_021387d0(void)
{
    s32 i;
    u32 id;
    s32 r;
    i = 0;
    goto c1;
b1:
    id = (u16)(data_ov008_02139b6a[i] + 0x4687);
    r = func_02085498(id, 0);
    func_02102d6c(&data_ov008_02139b78[i], id, (s16)(data_ov008_02139c6c[0] - r), data_ov008_02139c6e[i], 1, &data_ov008_02139b94[i], 0);
    i++;
c1:
    if (i < data_ov008_02139b60.f11) goto b1;
    i = data_ov008_02139b60.f11;
    goto c2;
b2:
    func_0205361c(&data_ov008_02139b78[i]);
    data_ov008_02139b94[i] = 0;
    i++;
c2:
    if (i < 3) goto b2;
}
#pragma opt_strength_reduction reset
