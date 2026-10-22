#include "types.h"
extern u32 data_0211ed0c[];
extern void func_02008528(u32);
extern void func_02006768(u32);
void func_02008760(void) {
    if (*(u16 *)data_0211ed0c != 0) return;
    *(u16 *)data_0211ed0c = 1;
    func_02008528(1);
    data_0211ed0c[1] = 0;
    data_0211ed0c[2] = 0;
    func_02006768(0x10);
}
