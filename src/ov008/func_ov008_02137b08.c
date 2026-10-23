#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad8[2];
    u8 arr[6];
    u8 f10;
    u8 f11;
    u8 pad12[0x3b];
    u8 flag0 : 1;
} S;

typedef struct {
    u16 f0, f2, f4;
} R;

extern S data_ov008_02139b60;

extern R *func_020cb60c(void);
extern u32 func_020cb648(u16 v);
extern void func_ov008_021349f8(u16 *out, u32 v);
extern u8 *func_020cb444(u32 v);

void func_ov008_02137b08(u32 a)
{
    R *r = func_020cb60c();
    u16 buf[4];
    s32 i;
    u8 *list;
    if (a == 0 || r == 0 || data_ov008_02139b60.f10 == 1) {
        return;
    }
    data_ov008_02139b60.flag0 = 1;
    data_ov008_02139b60.f6 = a;
    func_ov008_021349f8(buf, func_020cb648(r->f4));
    i = data_ov008_02139b60.f11 = 0;
    list = data_ov008_02139b60.arr;
    goto cond;
body:
    if (buf[i] != 0) {
        u8 *p = func_020cb444(buf[i]);
        list[data_ov008_02139b60.f11] = p[4];
        data_ov008_02139b60.f11 = ((volatile S *)&data_ov008_02139b60)->f11 + 1;
    }
    i++;
cond:
    if (i < 3) goto body;
}
