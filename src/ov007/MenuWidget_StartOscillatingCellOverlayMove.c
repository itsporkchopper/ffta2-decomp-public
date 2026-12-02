#include "menu_widget_kinds.h"

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void LineStepper_Init(LineStepper *lineStepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void MenuWidget_ApplyOscillatingCellOverlayPosition(MenuWidgetOscillatingCellOverlay *cellOverlay);

void MenuWidget_StartOscillatingCellOverlayMove(MenuWidgetOscillatingCellOverlay *cellOverlay, s16 targetX, s16 targetY, u16 duration)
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
        MI_CpuFill8(&cellOverlay->motion.stepperX, 0, sizeof(LineStepper));
        MI_CpuFill8(&cellOverlay->motion.stepperY, 0, sizeof(LineStepper));
        cellOverlay->motion.positionX = targetX;
        cellOverlay->motion.positionY = targetY;
        MenuWidget_ApplyOscillatingCellOverlayPosition(cellOverlay);
        return;
    }
    if (cellOverlay->motion.positionX != targetX) {
        LineStepper_Init(&cellOverlay->motion.stepperX, cellOverlay->motion.positionX, 0, targetX, (s16)duration);
    }
    if (cellOverlay->motion.positionY != targetY) {
        LineStepper_Init(&cellOverlay->motion.stepperY, cellOverlay->motion.positionY, 0, targetY, (s16)duration);
    }
}
