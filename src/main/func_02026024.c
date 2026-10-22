#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} data_02128014;
extern u8 data_02128050[];
extern s32 func_02027de8(u32);
extern void func_02027e44(u32);
extern void func_02009594(void *, u32, u32);
extern void func_020908a8(void);

u32 func_02026024(void)
{
    if (data_02128014.w14 == 0) {
        return 1;
    }
    if (func_02027de8(data_02128014.w14) != 0) {
        func_02027e44(data_02128014.w14);
    }
    data_02128014.w14 = 0;
    data_02128014.b18 = 0;
    data_02128014.b19 = 0;
    func_02009594(data_02128050, 0, 0x18);
    func_020908a8();
    return 1;
}
