#include "types.h"
extern void func_02008e98(void);
extern u32 func_02006b38(void);
extern void func_0200f5d8(u32);
extern void func_02009264(u32);
extern void func_0200670c(u32);
extern void func_02006798(u32);
extern void func_02008c4c(u32);
extern void func_01ff81e4(void);
void func_02008c78(u32 arg) {
    s32 cond = (*(vu16 *)0x027ffc40 == 2) ? 1 : 0;
    if (cond != 0) {
        func_02008e98();
    }
    func_0200f5d8((u16)func_02006b38());
    func_02009264(0);
    func_02009264(1);
    func_02009264(2);
    func_02009264(3);
    func_0200670c(0x40000);
    func_02006798(-1);
    *(vu32 *)0x027ffc20 = arg;
    func_02008c4c(0x10);
    func_01ff81e4();
}
