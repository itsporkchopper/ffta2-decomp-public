#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G gMenuGraphicsControl;
typedef struct { u8 b[8]; } T;
extern T gSubOamBuffer[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void SubOam_ClearRange(u32 a, s32 b)
{
    if (b < 0) {
        b = 0x7f;
    }
    MI_CpuFill8(&gSubOamBuffer[a], 0xc0, (u8)(b - a + 1) * 8);
    gMenuGraphicsControl.f10 = a;
}
