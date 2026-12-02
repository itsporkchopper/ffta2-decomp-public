#include "menu_widget_grid.h"

extern s32 LineStepper_IsDone(LineStepper *stepper);
extern void LineStepper_Step(LineStepper *stepper);
extern void MenuWidget_ApplyGridScrollOffset(MenuWidgetEntryGrid *grid, s32 offsetX, s32 offsetY);
extern BOOL MenuWidget_CanProcessGridInput(MenuWidgetEntryGrid *grid);
extern void MenuWidget_SetIconGridInputReady(MenuWidgetMaskedIconList *iconGrid, s32 inputReady);

void MenuWidget_StepGridScroll(MenuWidgetEntryGrid *grid)
{
    s32 axisStepped = 0;
    if (LineStepper_IsDone(&grid->scrollStepperX) == 0) {
        LineStepper_Step(&grid->scrollStepperX);
        axisStepped = 1;
    }
    if (LineStepper_IsDone(&grid->scrollStepperY) == 0) {
        LineStepper_Step(&grid->scrollStepperY);
        axisStepped = 1;
    }
    if (axisStepped == 0) {
        if (grid->scrollDelayCounter != 0) {
            grid->scrollDelayCounter--;
        }
    }
    MenuWidget_ApplyGridScrollOffset(grid, grid->scrollStepperX.currentX, grid->scrollStepperY.currentX);
    if (grid->maskedIconList != 0) {
        MenuWidget_SetIconGridInputReady(grid->maskedIconList, MenuWidget_CanProcessGridInput(grid));
    }
}
