#include "types.h"
extern u16 data_0211ecfc[];
extern void func_02008528(u32);
extern void func_020065f4(u32, void *);
extern void func_02006738(u32);
extern void func_020085cc(void);
void func_02008544(void) {
    if (data_0211ecfc[0] != 0) return;
    data_0211ecfc[0] = 1;
    func_02008528(0);
    ((u32 *)data_0211ecfc)[2] = 0;
    ((u32 *)data_0211ecfc)[3] = 0;
    *(vu16 *)0x04000102 = 0;
    *(vu16 *)0x04000100 = 0;
    *(vu16 *)0x04000102 = 0xc1;
    func_020065f4(8, func_020085cc);
    func_02006738(8);
    ((u32 *)data_0211ecfc)[1] = 0;
}
