#include "types.h"
extern s32 Sound_FinishCommonBankLoads(s32);
BOOL func_020f8cd8(void)
{
    s32 a = Sound_FinishCommonBankLoads(1);
    s32 b = Sound_FinishCommonBankLoads(2);
    return a * b != 0;
}
