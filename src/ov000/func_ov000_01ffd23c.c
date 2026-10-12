#include "types.h"
extern void func_02009650(void *a, void *b, u32 n);
extern void func_020021a8(void *a, void *b, void *c);
extern u8 data_027e1328[];
extern u8 data_027e12e8[];
void func_ov000_01ffd23c(void *a)
{
    func_02009650(a, data_027e1328, 0x40);
    func_020021a8(data_027e1328, data_027e12e8, data_027e1328);
}
