#include "types.h"

extern s32 LineStepper_IsDone(u8 *p);
extern void LineStepper_Step(u8 *p);
extern void MenuWidget_ApplyOscillatingCellOverlayPosition(u8 *p);

void MenuWidget_StepOscillatingCellOverlayPosition(u8 *p)
{
    BOOL c = 0;
    if (LineStepper_IsDone(p + 0x8c) == 0) {
        LineStepper_Step(p + 0x8c);
        c = 1;
        *(s16 *)(p + 0x84) = *(s16 *)(p + 0x8c);
    }
    if (LineStepper_IsDone(p + 0xa2) == 0) {
        LineStepper_Step(p + 0xa2);
        c = 1;
        *(s16 *)(p + 0x86) = *(s16 *)(p + 0xa2);
    }
    if (c != 0) {
        MenuWidget_ApplyOscillatingCellOverlayPosition(p);
    }
}
