#include "types.h"

extern void SubOam_ClearRange(s32, s32);
extern void func_02102d44(void);
extern void GX_ResetBankForSubBG(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void GX_SetBankForSubBG(s32);
extern void GX_ResetBankForSubOBJ(void);
extern void GX_SetBankForSubOBJ(s32);
extern void Bg_SetSubScroll(s32, s32, s32);

void func_021013f4(void)
{
    SubOam_ClearRange(0, -1);
    func_02102d44();
    GX_ResetBankForSubBG();
    MI_CpuFill8((void *)0x06840000, 0, 0x20000);
    GX_SetBankForSubBG(4);
    GX_ResetBankForSubOBJ();
    MI_CpuFill8((void *)0x068a0000, 0, 0x4000);
    GX_SetBankForSubOBJ(0x100);
    Bg_SetSubScroll(0, 0, 0);
    Bg_SetSubScroll(1, 0, 0);
    Bg_SetSubScroll(2, 0, 0);
    Bg_SetSubScroll(3, 0, 0);
}
