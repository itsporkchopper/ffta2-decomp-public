#include "types.h"

extern void func_02102a44(s32, s32);
extern void func_02102d44(void);
extern void func_020043b8(void);
extern void func_02009594(void *, s32, s32);
extern void func_020040e8(s32);
extern void func_020043cc(void);
extern void func_02004190(s32);
extern void func_020883f4(s32, s32, s32);

void func_021013f4(void)
{
    func_02102a44(0, -1);
    func_02102d44();
    func_020043b8();
    func_02009594((void *)0x06840000, 0, 0x20000);
    func_020040e8(4);
    func_020043cc();
    func_02009594((void *)0x068a0000, 0, 0x4000);
    func_02004190(0x100);
    func_020883f4(0, 0, 0);
    func_020883f4(1, 0, 0);
    func_020883f4(2, 0, 0);
    func_020883f4(3, 0, 0);
}
