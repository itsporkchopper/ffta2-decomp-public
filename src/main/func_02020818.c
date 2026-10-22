#include "types.h"

extern u8 data_021277e5;
extern u8 data_021277e7;
extern u8 data_021277f0[];
extern u8 data_021277e4;
extern u8 data_02127838[];
extern u8 data_02127cf8[];
extern u32 data_021277b4;
extern u32 data_021277b0;
extern u32 data_021277ac;
extern u32 data_02127764;

extern void func_0200c148(u8 *p);
extern void func_020207d0(void);
extern void func_02020760(void);
extern void func_02007034(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);
extern void func_0200738c(u8 *p);

void func_02020818(void)
{
    data_021277e5 = 0;
    data_021277e7 = 0;
    func_0200c148(data_021277f0);
    func_020207d0();
    data_021277e4 = 0;
    func_02007034(data_02127838, func_02020760, 0, data_02127cf8, 0x400, 0xf);
    func_0200738c(data_02127838);
    data_021277b4 = 0x1360f0;
    data_021277b0 = 0x1360f0;
    data_021277ac = 0;
    data_02127764 = 1;
}
