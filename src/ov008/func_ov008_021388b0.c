#include "types.h"

typedef struct {
    u16 f0, f2, f4, f6, f8;
    u8 pad_a[6];
    u8 f10;
    u8 f11, f12, f13, f14, f15;
    u8 pad_16[0x2a];
    u16 f40;
    u8 pad_42[6];
    s16 f48, f4a;
    u8 pad_4c;
    u8 flag0 : 1;
} S;

extern S data_ov008_02139b60;
extern u8 data_ov008_02139b90[];
extern u8 *data_ov008_02139b40;

extern void Bg_SetSubScroll(u32 a, u32 b, s32 c);
extern void func_0205361c(void *p);

void func_ov008_021388b0(void)
{
    if (data_ov008_02139b60.f4a != 0) {
        data_ov008_02139b60.flag0 = 1;
    }
    data_ov008_02139b60.f48 = data_ov008_02139b60.f48 + data_ov008_02139b60.f4a;
    Bg_SetSubScroll(3, 0, -data_ov008_02139b60.f48);
    if (data_ov008_02139b60.f48 < 0) {
        data_ov008_02139b60.f48 = 0;
        data_ov008_02139b60.f4a = 0;
        Bg_SetSubScroll(3, 0, -data_ov008_02139b60.f48);
    } else if (data_ov008_02139b60.f48 > 0x30) {
        data_ov008_02139b60.f48 = 0x30;
        data_ov008_02139b60.f4a = 0;
        data_ov008_02139b60.f10 = 0;
        Bg_SetSubScroll(3, 0, -data_ov008_02139b60.f48);
        func_0205361c(data_ov008_02139b90);
        data_ov008_02139b60.f40 = 0;
        data_ov008_02139b60.f8 = 0;
        data_ov008_02139b60.f13 = 0;
        *(u16 *)(data_ov008_02139b40 + 0x18ba) = 0;
    }
    data_ov008_02139b60.f15++;
    if (data_ov008_02139b60.f15 % 12 == 0) {
        data_ov008_02139b60.flag0 = 1;
        if (data_ov008_02139b60.f15 >= 0x24) {
            data_ov008_02139b60.f15 = 0;
        }
    }
}
