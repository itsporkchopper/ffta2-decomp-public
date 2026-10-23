#include "types.h"

extern char abs_0000ffff[];
extern void func_02091b40(s32);
extern void func_020912b8(s32);
extern void func_02093c6c(s32);
extern void func_02093acc(s32);
extern void func_02091ba8(void);

void func_020da8c4(void)
{
    func_02091b40((s32)abs_0000ffff);
    func_020912b8(0x82);
    func_02093c6c(1);
    func_02093acc(0);
    func_02091ba8();
}
