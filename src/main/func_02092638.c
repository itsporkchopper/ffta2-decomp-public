#include "types.h"
extern s32 data_0212ef14;
extern s32 func_020415ec();
void func_02092638(s32 a)
{
    if (data_0212ef14 == 0) return;
    data_0212ef14 = func_020415ec(data_0212ef14, a);
}
