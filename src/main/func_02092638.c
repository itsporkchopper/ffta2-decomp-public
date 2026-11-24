#include "types.h"
extern s32 data_0212ef14;
extern s32 List_Remove();
void func_02092638(s32 a)
{
    if (data_0212ef14 == 0) return;
    data_0212ef14 = List_Remove(data_0212ef14, a);
}
