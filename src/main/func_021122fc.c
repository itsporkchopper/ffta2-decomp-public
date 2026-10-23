#include "types.h"

extern void func_021121f0(s32);
extern s32 data_021326d4;
extern struct { u8 pad[4]; s16 f4; } data_02132634;

void func_021122fc(s32 a)
{
    s32 v;
    func_021121f0(2);
    v = data_021326d4;
    data_02132634.f4 = a;
    if (v == 0) data_021326d4 = 2;
}
