#include "types.h"

extern s32 LineStepper_IsDone(u8 *p);
extern void LineStepper_Step(u8 *p);
extern void MenuWidget_ApplyGridScrollOffset(u8 *p, s32 a, s32 b);
extern BOOL MenuWidget_CanProcessGridInput(u8 *p);
extern void func_ov007_0214018c(u32 o, s32 v);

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
        func_ov007_0214018c(*(u32 *)(grid + 0x720), MenuWidget_CanProcessGridInput(grid));
    }
}
