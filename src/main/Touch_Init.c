#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D gTouch;
extern void MI_CpuFill8(void *, s32, s32);
extern void func_0200d9c8(void);
extern s32 func_0200da40(void *);
extern void OS_Terminate(void);
extern void func_0200dad4(void *);

void Touch_Init(void)
{
    u32 buf[2];
    MI_CpuFill8(&gTouch, 0, 0x18);
    gTouch.b10 = 1;
    gTouch.h4 = 0;
    gTouch.h6 = 0;
    func_0200d9c8();
    if (func_0200da40(buf) == 0) {
        OS_Terminate();
    }
    func_0200dad4(buf);
}
