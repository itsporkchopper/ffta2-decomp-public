#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void LineStepper_Init(u8 *p, s32 a, s32 b, s32 c, s32 d);
extern void MenuWidget_ApplyOscillatingCellOverlayPosition(u8 *p);

void MenuWidget_StartOscillatingCellOverlayMove(u8 *p, s16 a, s16 b, u16 n)
{
    if (p == 0) {
        return;
    }
    if (n <= 1) {
        n = 0;
    } else {
        n = n - 1;
    }
    if (n == 0) {
        MI_CpuFill8(p + 0x8c, 0, 0x16);
        MI_CpuFill8(p + 0xa2, 0, 0x16);
        *(s16 *)(p + 0x84) = a;
        *(s16 *)(p + 0x86) = b;
        MenuWidget_ApplyOscillatingCellOverlayPosition(p);
        return;
    }
    if (*(s16 *)(p + 0x84) != a) {
        LineStepper_Init(p + 0x8c, *(s16 *)(p + 0x84), 0, a, (s16)n);
    }
    if (*(s16 *)(p + 0x86) != b) {
        LineStepper_Init(p + 0xa2, *(s16 *)(p + 0x86), 0, b, (s16)n);
    }
}
