#include "types.h"

extern void SubOam_ClearRange(s32, s32);
extern void func_02102d44(void);
extern void func_020043b8(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void GX_SetBankForSubBG(s32);
extern void func_020043cc(void);
extern void GX_SetBankForSubOBJ(s32);
extern void Bg_SetSubScroll(s32, s32, s32);

void func_021013f4(void)
{
    SubOam_ClearRange(0, -1);
    func_02102d44();
    func_020043b8();
    MI_CpuFill8((void *)0x06840000, 0, 0x20000);
    GX_SetBankForSubBG(4);
    func_020043cc();
    MI_CpuFill8((void *)0x068a0000, 0, 0x4000);
    GX_SetBankForSubOBJ(0x100);
    Bg_SetSubScroll(0, 0, 0);
    Bg_SetSubScroll(1, 0, 0);
    Bg_SetSubScroll(2, 0, 0);
    Bg_SetSubScroll(3, 0, 0);
}
