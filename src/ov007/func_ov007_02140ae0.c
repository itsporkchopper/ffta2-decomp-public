#include "types.h"

extern s32 LineStepper_IsDone(u8 *p);

BOOL func_ov007_02140ae0(u8 *p)
{
    if (p == 0) {
        return 0;
    }
    if (LineStepper_IsDone(p + 0x6d8) == 0) {
        return 1;
    }
    return LineStepper_IsDone(p + 0x6ee) == 0;
}
