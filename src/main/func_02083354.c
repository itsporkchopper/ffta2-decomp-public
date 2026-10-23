#include "types.h"
extern void func_02009594(void *, u32, u32);
extern void func_02007b10(void);
extern void func_02007ba0(void);
extern u8 data_0212b0a0[];
extern u8 data_02129aa0[];
void func_02083354(void)
{
    func_02009594(data_0212b0a0, 0, 0x3400);
    func_02009594(data_02129aa0, 0, 0x1600);
    func_02007b10();
    func_02007ba0();
}
