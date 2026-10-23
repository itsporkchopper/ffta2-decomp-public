#include "types.h"

extern u8 data_0211e88c[];
extern u8 data_0211e890[];
extern void func_0205361c(void *p);
extern void func_0210de1c(s32 a, s32 b);

void func_02111a24(void)
{
    func_0205361c(data_0211e88c);
    func_0205361c(data_0211e890);
    func_0210de1c(6, 1);
}
