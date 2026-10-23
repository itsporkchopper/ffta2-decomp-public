#include "types.h"
extern s32 func_02091b04(void);
extern void func_02020b00(void);
s32 func_0209cfb4(void *o, void *p)
{
    if (func_02091b04() == 0) return 0x10;
    func_02020b00();
    return 0x26;
}
