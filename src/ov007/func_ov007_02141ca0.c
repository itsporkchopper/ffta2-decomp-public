#include "types.h"

extern void func_0210691c(u32 v);
extern void func_020b1cfc(u32 a, u32 b, void *fn, void *args);
extern void func_ov007_0214116c(void);

void func_ov007_02141ca0(u32 a, u32 b)
{
    u32 args[3];
    args[1] = a;
    args[2] = b;
    func_0210691c(1);
    func_020b1cfc(0, 0x734, func_ov007_0214116c, args);
}
