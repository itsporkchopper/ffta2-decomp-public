#include "menu_widget_grid.h"

extern s32 LineStepper_IsDone(LineStepper *stepper);

BOOL MenuWidget_IsGridScrollInProgress(MenuWidgetEntryGrid *grid)
{
    if (grid == 0) {
        return 0;
    }
    if (LineStepper_IsDone(&grid->scrollStepperX) == 0) {
        return 1;
    }
    return LineStepper_IsDone(&grid->scrollStepperY) == 0;
}
