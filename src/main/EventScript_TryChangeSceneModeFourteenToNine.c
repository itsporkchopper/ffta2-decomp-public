#include "types.h"

extern s32 func_02089508(void);
extern void func_020894f8(s32);

s32 EventScript_TryChangeSceneModeFourteenToNine(void)
{
    if (func_02089508() != 0xe) return 0;
    func_020894f8(9);
    return 1;
}
