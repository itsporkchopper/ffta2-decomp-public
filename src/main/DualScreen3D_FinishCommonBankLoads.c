#include "types.h"
extern s32 Sound_FinishCommonBankLoads(s32);
BOOL DualScreen3D_FinishCommonBankLoads(void)
{
    s32 a = Sound_FinishCommonBankLoads(1);
    s32 b = Sound_FinishCommonBankLoads(2);
    return a * b != 0;
}
