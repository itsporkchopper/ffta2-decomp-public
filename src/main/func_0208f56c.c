#include "types.h"
extern struct { u8 p[0x30]; s32 f30; } *data_0212eea8;
extern s32 func_0208f048(void);
extern s32 func_02019d3c(s32, s32);
extern void func_0200523c(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_0208f56c(s32 a)
{
    s32 d = 0x1000;
    s32 x, y;
    *(vu32 *)0x4000440 = 0;
    if (func_0208f048() != 0) {
        if (data_0212eea8->f30 != 0) d = data_0212eea8->f30;
    }
    x = func_02019d3c(0xc0000, d);
    y = func_02019d3c(0x100000, d);
    func_0200523c(0x60, -(x - 0x60), 0x80, -(y - 0x80), 0, 0x80000, 0x1000, 1, a);
}
