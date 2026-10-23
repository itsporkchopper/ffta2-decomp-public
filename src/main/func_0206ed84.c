#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020ee504(u8 *a);
extern void func_0201f188(u8 *a);

void func_0206ed84(void)
{
    if (*(u8 **)(func_020672ec() + 0xc000 + 0x924) == 0) return;
    func_020ee504(*(u8 **)(func_020672ec() + 0xc000 + 0x924));
    func_0201f188(*(u8 **)(func_020672ec() + 0xc000 + 0x924));
    *(u8 **)(func_020672ec() + 0xc000 + 0x924) = 0;
}
