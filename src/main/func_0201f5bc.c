#include "types.h"

extern u8 data_021261e4[];
extern u8 data_0212619c[];
extern u8 data_02126194;
extern u32 data_021276fc;
extern u8 data_02127634[];
extern u32 data_021276f4;
extern u8 data_02126e30[];

extern void func_0200c148(u8 *p);
extern void func_0201f6a8(void);
extern u32 func_02006b38(void);
extern void func_0201f850(void);
extern void func_02007034(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);

void func_0201f5bc(void)
{
    func_0200c148(data_021261e4);
    func_0200c148(data_0212619c);
    data_02126194 = 0;
    func_0201f6a8();
    data_021276fc = func_02006b38();
    func_02007034(data_02127634, func_0201f850, 0, data_02126e30 + 0x804, 0x800, 0x12);
    data_021276f4 = 1;
}
