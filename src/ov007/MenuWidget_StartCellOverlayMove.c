#include "types.h"

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void LineStepper_Init(u8 *lineStepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void MenuWidget_ApplyCellOverlayPosition(u8 *cellOverlay);

void MenuWidget_StartCellOverlayMove(u8 *cellOverlay, s16 targetX, s16 targetY, u16 duration)
{
    if (cellOverlay == 0) {
        return;
    }
    if (duration <= 1) {
        duration = 0;
    } else {
        duration = duration - 1;
    }
    if (duration == 0) {
        MI_CpuFill8(cellOverlay + 0x8c, 0, 0x16);
        MI_CpuFill8(cellOverlay + 0xa2, 0, 0x16);
        *(s16 *)(cellOverlay + 0x84) = targetX;
        *(s16 *)(cellOverlay + 0x86) = targetY;
        MenuWidget_ApplyCellOverlayPosition(cellOverlay);
        return;
    }
    if (*(s16 *)(cellOverlay + 0x84) != targetX) {
        LineStepper_Init(cellOverlay + 0x8c, *(s16 *)(cellOverlay + 0x84), 0, targetX, (s16)duration);
    }
    if (*(s16 *)(cellOverlay + 0x86) != targetY) {
        LineStepper_Init(cellOverlay + 0xa2, *(s16 *)(cellOverlay + 0x86), 0, targetY, (s16)duration);
    }
}
