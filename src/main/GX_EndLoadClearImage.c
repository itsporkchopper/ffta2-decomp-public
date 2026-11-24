#include "types.h"

extern s32 GXi_DmaId;
extern struct { u32 mode; u32 p4; u32 p8; u32 pc; u32 addr; } data_0211e91c;
extern void MI_WaitDma(s32);
extern void func_02003f94(u32);

void GX_EndLoadClearImage(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    func_02003f94(data_0211e91c.mode);
    data_0211e91c.mode = 0;
    data_0211e91c.addr = 0;
}
