#include "menu_widget_kinds.h"

extern s32 LineStepper_IsDone(LineStepper *stepper);
extern void LineStepper_Step(LineStepper *stepper);
extern void MenuWidget_ApplyOscillatingCellOverlayPosition(MenuWidgetOscillatingCellOverlay *window);

void MenuWidget_StepOscillatingCellOverlayPosition(MenuWidgetOscillatingCellOverlay *cellOverlay)
{
    BOOL positionChanged = 0;
    if (LineStepper_IsDone(&cellOverlay->motion.stepperX) == 0) {
        LineStepper_Step(&cellOverlay->motion.stepperX);
        positionChanged = 1;
        cellOverlay->motion.positionX = cellOverlay->motion.stepperX.currentX;
    }
    if (LineStepper_IsDone(&cellOverlay->motion.stepperY) == 0) {
        LineStepper_Step(&cellOverlay->motion.stepperY);
        positionChanged = 1;
        cellOverlay->motion.positionY = cellOverlay->motion.stepperY.currentX;
    }
    if (positionChanged != 0) {
        MenuWidget_ApplyOscillatingCellOverlayPosition(cellOverlay);
    }
}
