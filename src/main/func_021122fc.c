#include "types.h"
extern void func_021121f0(s32);
extern s32 data_021326d4[];
extern s16 data_02132634[];
void func_021122fc(s32 a)
{
    s32 v;
    func_021121f0(2);
    v = data_021326d4[0];
    data_02132634[2] = a;
    if (v == 0) data_021326d4[0] = 2;
}
