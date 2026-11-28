#include "types.h"

extern s32 LineStepper_IsDone(u8 *stepper);
extern void LineStepper_Step(u8 *stepper);
extern void MenuWidget_ApplyGridScrollOffset(u8 *grid, s32 offsetX, s32 offsetY);
extern BOOL MenuWidget_CanProcessGridInput(u8 *grid);
extern void MenuWidget_SetIconGridInputReady(u32 iconGrid, s32 inputReady);

void MenuWidget_StepGridScroll(u8 *grid)
{
    s32 axisStepped = 0;
    if (LineStepper_IsDone(grid + 0x6d8) == 0) {
        LineStepper_Step(grid + 0x6d8);
        axisStepped = 1;
    }
    if (LineStepper_IsDone(grid + 0x6ee) == 0) {
        LineStepper_Step(grid + 0x6ee);
        axisStepped = 1;
    }
    if (axisStepped == 0) {
        if (grid[0x85] != 0) {
            grid[0x85]--;
        }
    }
    MenuWidget_ApplyGridScrollOffset(grid, *(s16 *)(grid + 0x6d8), *(s16 *)(grid + 0x6ee));
    if (*(u32 *)(grid + 0x720) != 0) {
        MenuWidget_SetIconGridInputReady(*(u32 *)(grid + 0x720), MenuWidget_CanProcessGridInput(grid));
    }
}
